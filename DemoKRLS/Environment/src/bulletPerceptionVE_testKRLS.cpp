#include "bulletPerceptionVE_testKRLS.h"

#include "catController.h"
#include "catchGoal.h"

//bullet stuff
#include "GlutStuff.h"
#include "btBulletDynamicsCommon.h"
#include "btBulletWorldImporter.h"
#include "GLDebugDrawer.h"
#include "LinearMath/btAabbUtil2.h"

//ORPHEUS includes
#include <Metamodel/mentalImage.h>
#include <SimulationEngine/simulationEngine.h>
#include <SimulationEngine/simulationLocal.h>
#include <SimulationEngine/simulationRemote.h>
#include <ModelTraining/modelFactory.h>
#include <ValueSpecifications/valueBag.h>
#include <ValueSpecifications/valueSpecification.h>
#include <Tools/base64.h>
#include "ModelTraining/modelTrainer.h"

//utils
#include <stdio.h> //printf debugging
#include <iostream>
#include <time.h>

static GLDebugDrawer gDebugDraw;

//----------------------------------------------------------------------------------------------------------------------------------------//

BulletPerceptionVE::BulletPerceptionVE(float perceptionDelay)
{
    //----------------------------------------------------------------------------------//
    //Demo Parameters
    
    _nrOfBirds = 1;
    
    _nrOfObstacles = 0; // first 4 are fixed, rest are randomly placed (if more specified)
    
    _boxObstacles = true; // true -> boxes ; false -> cylinders
    
    _nrDecisionSims = 20; // less will make it harder to find solutions, more will use more CPU power
    
    // Bird view distance
    // 0   = no sight (naive birds) :: No need for hiding to catch any birds
    // 50  = distance between obstacles (medium difficulty) :: Cat begins to hide more
    // 100 = high difficulty :: Cat mainly uses hiding
    _birdViewDistance = 0;
    //----------------------------------------------------------------------------------//
    
    //----------------------------------------------------------------------------------//
    srand (time(NULL));
    _numberOfEntities = _nrOfBirds + _nrOfObstacles + 2; // +2 -> the ground and the cat
    _unifiedStepSize = 0.10f;
    _lastPerception = boost::posix_time::microsec_clock::local_time();
    _perceptionDelay = perceptionDelay;
    _programStartTime = boost::posix_time::microsec_clock::local_time();
    //----------------------------------------------------------------------------------//
    
    boost::shared_ptr<orpheus::model_training::TrainingSession> sess = boost::shared_ptr<orpheus::model_training::TrainingSession>(new orpheus::model_training::TrainingSession());
    
    boost::shared_ptr<orpheus::models::Model> physics = orpheus::model_training::ModelFactory::getInstance()->createModel("BulletPhysics");
    sess->addModel(physics);
    boost::shared_ptr<orpheus::models::Model> krlsX = orpheus::model_training::ModelFactory::getInstance()->createModel("KRLS");
    krlsX->accessParameters().content()["resultField"] = orpheus::value_specifications::ValueSpecification::String("vx");
    sess->addModel(krlsX);
    boost::shared_ptr<orpheus::models::Model> krlsY = orpheus::model_training::ModelFactory::getInstance()->createModel("KRLS");
    krlsY->accessParameters().content()["resultField"] = orpheus::value_specifications::ValueSpecification::String("vy");
    sess->addModel(krlsY);
    boost::shared_ptr<orpheus::models::Model> krlsZ = orpheus::model_training::ModelFactory::getInstance()->createModel("KRLS");
    krlsZ->accessParameters().content()["resultField"] = orpheus::value_specifications::ValueSpecification::String("vz");
    sess->addModel(krlsZ);
    
    sess->start();
    orpheus::model_training::ModelTrainer::getInstance()->addSession(sess);
}

BulletPerceptionVE::~BulletPerceptionVE()
{
    erase();
}

//----------------------------------------------------------------------------------------------------------------------------------------//

///The MyOverlapCallback is used to show how to collect object that overlap with a given bounding box defined by aabbMin and aabbMax. 
///See m_dynamicsWorld->getBroadphase()->aabbTest.
struct MyOverlapCallback: public btBroadphaseAabbCallback
{
    btVector3 m_queryAabbMin;
    btVector3 m_queryAabbMax;
    
    int m_numOverlap;
    MyOverlapCallback(const btVector3& aabbMin, const btVector3& aabbMax ) : m_queryAabbMin(aabbMin),m_queryAabbMax(aabbMax),m_numOverlap(0)    {}
    virtual bool    process(const btBroadphaseProxy* proxy)
    {
        btVector3 proxyAabbMin,proxyAabbMax;
        btCollisionObject* colObj0 = (btCollisionObject*)proxy->m_clientObject;
        colObj0->getCollisionShape()->getAabb(colObj0->getWorldTransform(),proxyAabbMin,proxyAabbMax);
        if (TestAabbAgainstAabb2(proxyAabbMin,proxyAabbMax,m_queryAabbMin,m_queryAabbMax))
        {
            m_numOverlap++;
        }
        return true;
    }
};
void BulletPerceptionVE::step(float dt)
{
    step(dt, false);
}

void BulletPerceptionVE::step(float /*dt*/, bool display)
{
    static boost::posix_time::ptime lastNow = boost::posix_time::microsec_clock::local_time();
    boost::posix_time::ptime now = boost::posix_time::microsec_clock::local_time();
    
    if (display)
    {
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    }
    
    //testing debug draw !!
    gDebugDraw.drawLine(btVector3(0.0f, 0.0f, 0.0f),btVector3(0.0f, 10.0f, 0.0f),btVector3(1.0f, 0.0f, 0.0f));
    
    ///step the simulation
    if (m_dynamicsWorld)
    {
        boost::posix_time::time_duration msdiff = now - lastNow;
        float dt = msdiff.total_milliseconds()/1000.0f;
        
        //std::cerr << "dt = " << dt << std::endl;
        
        //step agents
        _orphy->step(dt);
        
        for (int i=0; i<_birds.size(); ++i)
        {
            _birds[i]->step(dt);
        }
        
        m_dynamicsWorld->stepSimulation(dt, 200);
        
        //write to file for plotting !
        static btVector3 lastOrphyPos = btVector3(0.0f, 0.0f, 0.0f);
        btVector3 orphyPos = _orphy->getOrigin();
        orphyPos.setY(0.0f);
        if ((orphyPos-lastOrphyPos).length() > 0.2f)
        {
            //FILE* dataFile = fopen("../TrajectoryPlotter/data.txt", "a+");
            //fprintf(dataFile, "%f %f %f\n", orphyPos.x(), orphyPos.y(), orphyPos.z());
            //fclose(dataFile);
            lastOrphyPos = orphyPos;
        }
        
        //optional but useful: debug drawing
        if (display)
        {
            m_dynamicsWorld->debugDrawWorld();
        }

        btVector3 aabbMin(1,1,1);
        btVector3 aabbMax(2,2,2);

        MyOverlapCallback aabbOverlap(aabbMin,aabbMax);
        m_dynamicsWorld->getBroadphase()->aabbTest(aabbMin,aabbMax,aabbOverlap);
        
        
        boost::posix_time::ptime now2 = boost::posix_time::microsec_clock::local_time();
        boost::posix_time::time_duration msdiff2 = now2 - _lastPerception;
        float delay = msdiff2.total_milliseconds()/1000.0f;
        if (delay >= _perceptionDelay)
        {
            //std::cerr << delay << std::endl;
            buildPerception();
            _lastPerception = boost::posix_time::microsec_clock::local_time();
        }
    }
    
    if (display)
    {
        renderme();
        glFlush();
        swapBuffers();
    }
    
    //lastNow = now;
    lastNow = boost::posix_time::microsec_clock::local_time();
    
    boost::this_thread::sleep(boost::posix_time::milliseconds((_unifiedStepSize)*1000));
}

void BulletPerceptionVE::clientMoveAndDisplay()
{
    step(0.0f, true);
}

void BulletPerceptionVE::displayCallback(void)
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);    
    renderme();

    //optional but useful: debug drawing to detect problems
    if (m_dynamicsWorld)
        m_dynamicsWorld->debugDrawWorld();

    glFlush();
    swapBuffers();
}

void BulletPerceptionVE::initPhysics()
{
    initialize();
}

void BulletPerceptionVE::initialize()
{
    setTexturing(true);
    setShadows(true);

    setCameraDistance(btScalar(50.));

    ///collision configuration contains default setup for memory, collision setup
    m_collisionConfiguration = new btDefaultCollisionConfiguration();
    //m_collisionConfiguration->setConvexConvexMultipointIterations();

    ///use the default collision dispatcher. For parallel processing you can use a diffent dispatcher (see Extras/BulletMultiThreaded)
    m_dispatcher = new    btCollisionDispatcher(m_collisionConfiguration);

    m_broadphase = new btDbvtBroadphase();

    ///the default constraint solver. For parallel processing you can use a different solver (see Extras/BulletMultiThreaded)
    btSequentialImpulseConstraintSolver* sol = new btSequentialImpulseConstraintSolver;
    m_solver = sol;

    m_dynamicsWorld = new btDiscreteDynamicsWorld(m_dispatcher,m_broadphase,m_solver,m_collisionConfiguration);
    //m_dynamicsWorld->setDebugDrawer(&gDebugDraw);
    
    m_dynamicsWorld->setGravity(btVector3(0,-10,0));
}

void BulletPerceptionVE::createScene()
{
    ///create a few basic rigid bodies
    btBoxShape* groundShape = new btBoxShape(btVector3(btScalar(500.),btScalar(50.),btScalar(500.)));
    //groundShape->initializePolyhedralFeatures();
//    btCollisionShape* groundShape = new btStaticPlaneShape(btVector3(0,1,0),50);
    
    m_collisionShapes.push_back(groundShape);

    btTransform groundTransform;
    groundTransform.setIdentity();
    groundTransform.setOrigin(btVector3(0,-50,0));
    
    //We can also use DemoApplication::localCreateRigidBody, but for clarity it is provided here:
    {
        btScalar mass(0.);

        //rigidbody is dynamic if and only if mass is non zero, otherwise static
        bool isDynamic = (mass != 0.f);

        btVector3 localInertia(0,0,0);
        if (isDynamic)
            groundShape->calculateLocalInertia(mass,localInertia);

        //using motionstate is recommended, it provides interpolation capabilities, and only synchronizes 'active' objects
        btDefaultMotionState* myMotionState = new btDefaultMotionState(groundTransform);
        btRigidBody::btRigidBodyConstructionInfo rbInfo(mass,myMotionState,groundShape,localInertia);
        btRigidBody* body = new btRigidBody(rbInfo);
        
        body->setFriction(0.0f);
        
        //add the body to the dynamics world
        m_dynamicsWorld->addRigidBody(body);
    }
    
    //populate Orphy environment
    _orphy = boost::shared_ptr<OrphyCat>(new OrphyCat(m_dynamicsWorld));
    _orphy->setBeginningOfTime(_programStartTime);
    _orphy->setDebugDrawer(&gDebugDraw);
    
    for (int i=0; i<_nrOfBirds; ++i)
    {
        boost::shared_ptr<Bird> bird = boost::shared_ptr<Bird>(new Bird(m_dynamicsWorld));
        bird->setViewDistance(_birdViewDistance);
        bird->setDebugDrawer(&gDebugDraw);
        bird->addRunAway(_orphy);
        _orphy->addBird(bird);
        _birds.push_back(bird);
    }
    
    //write to file for plotting !
    /*
    FILE* dataFile = fopen("../TrajectoryPlotter/data.txt", "w+");
    fclose(dataFile);
    FILE* yummyFile = fopen("../TrajectoryPlotter/yummy.txt", "w+");
    fclose(yummyFile);
    FILE* obstacleFile = fopen("../TrajectoryPlotter/obstacles.txt", "w+");
    */
    for (int i=0; i<_nrOfObstacles; ++i)
    {
        btCollisionShape* obsShape;
        if (_boxObstacles)
        {
            obsShape = new btBoxShape(btVector3(5.0f,10.0f,5.0f));
        }
        else
        {
            obsShape = new btCylinderShape(btVector3(5.0f,10.0f,5.0f));
        }
    
        /// Create Dynamic Objects
        btTransform startTransform;
        startTransform.setIdentity();
    
        btScalar mass(0.f);
    
        //rigidbody is dynamic if and only if mass is non zero, otherwise static
        bool isDynamic = (mass != 0.f);
    
        btVector3 localInertia(0,0,0);
        if (isDynamic)
            obsShape->calculateLocalInertia(mass,localInertia);
        
        btVector3 location = btVector3(btScalar((((float)rand())/RAND_MAX)*100.0f-50.0f), btScalar(10.0f), (((float)rand())/RAND_MAX)*100.0f-50.0f);
        
        //make same obstacles
        switch (i)
        {
            case 0: location = btVector3(-30.0f, 10.000000f, -30.0f); break;
            case 1: location = btVector3(-30.0f, 10.000000f, 30.0f); break;
            case 2: location = btVector3(30.0f, 10.000000f, 30.f); break;
            case 3: location = btVector3(30.0f, 10.000000f, -30.0f); break;
        }
        startTransform.setOrigin(location);
        
        //write to file for plotting!
        //fprintf(obstacleFile, "%f %f %f\n", location.x(), location.y(), location.z());
        
        //using motionstate is recommended, it provides interpolation capabilities, and only synchronizes 'active' objects
        btDefaultMotionState* myMotionState = new btDefaultMotionState(startTransform);
        btRigidBody::btRigidBodyConstructionInfo rbInfo(mass,myMotionState,obsShape,localInertia);
        btRigidBody *body = new btRigidBody(rbInfo);
        
        body->setFriction(0.0f);
        
        m_dynamicsWorld->addRigidBody(body);
    }
    
    //fclose(obstacleFile);
}

void BulletPerceptionVE::reset()
{
    erase();
    initialize();
}

void BulletPerceptionVE::erase()
{
    //cleanup in the reverse order of creation/initialization

    //remove the rigidbodies from the dynamics world and delete them
    int i;
    if (m_dynamicsWorld)
    {
        for (i=m_dynamicsWorld->getNumCollisionObjects()-1; i>=0 ;i--)
        {
            btCollisionObject* obj = m_dynamicsWorld->getCollisionObjectArray()[i];
            btRigidBody* body = btRigidBody::upcast(obj);
            if (body && body->getMotionState())
            {
                delete body->getMotionState();
            }
            m_dynamicsWorld->removeCollisionObject( obj );
            delete obj;
        }
    }

    //delete collision shapes
    for (int j=0;j<m_collisionShapes.size();j++)
    {
        btCollisionShape* shape = m_collisionShapes[j];
        delete shape;
    }
    m_collisionShapes.clear();

    if (m_dynamicsWorld) delete m_dynamicsWorld;
    
    if (m_solver) delete m_solver;
    
    if (m_broadphase) delete m_broadphase;
    
    if (m_dispatcher) delete m_dispatcher;

    if (m_collisionConfiguration) delete m_collisionConfiguration;
    
    m_dynamicsWorld = NULL;
    m_solver = NULL;
    m_broadphase = NULL;
    m_dispatcher = NULL;
    m_collisionConfiguration = NULL;
}


void BulletPerceptionVE::buildPerception()
{
    //-------------------------------------------------------------------------------------------------------------------------------------------//
    // Build mental image
    
    boost::shared_ptr<orpheus::metamodel::MentalImage> img = boost::shared_ptr<orpheus::metamodel::MentalImage>(new orpheus::metamodel::MentalImage());
    
    if (m_dynamicsWorld)
    {
        //std::cerr << "real nr of objects: " << m_dynamicsWorld->getNumCollisionObjects() << std::endl;
        for (int i=0; i<m_dynamicsWorld->getNumCollisionObjects(); ++i)
        {
            btCollisionObject* obj = m_dynamicsWorld->getCollisionObjectArray()[i];
            btRigidBody* body = btRigidBody::upcast(obj);
            btCollisionShape* colShape = body->getCollisionShape();
            
            btTransform loc;
            loc.setIdentity();
            body->getMotionState()->getWorldTransform(loc);
            orpheus::metamodel::MentalEntity pobj;
            if (colShape)
            {
                std::string shName = colShape->getName();
                shName = boost::to_upper_copy(shName);
                pobj.sh = shName;
                if (shName == "BOX")
                {
                    btVector3 size = ((btBoxShape*)colShape)->getHalfExtentsWithoutMargin();
                    pobj.shSize = BulletToEigen(size);
                }
                else if (shName == "SPHERE")
                {
                    btScalar radius = ((btSphereShape*)colShape)->getRadius();
                    pobj.shSize[0] = radius;
                }
                else if (shName == "CONE")
                {
                    btScalar radius = ((btConeShape*)colShape)->getRadius();
                    btScalar height = ((btConeShape*)colShape)->getHeight();
                    pobj.shSize[0] = radius;
                    pobj.shSize[1] = height;
                }
                else if (shName == "CAPSULESHAPE")
                {
                    btScalar radius = ((btCapsuleShape*)colShape)->getRadius();
                    btScalar height = ((btCapsuleShape*)colShape)->getHalfHeight()*2.0f;
                    pobj.shSize[0] = radius;
                    pobj.shSize[1] = height;
                }
                else if (shName == "CAPSULEX")
                {
                    btScalar radius = ((btCapsuleShape*)colShape)->getRadius();
                    btScalar height = ((btCapsuleShape*)colShape)->getHalfHeight()*2.0f;
                    pobj.shSize[0] = radius;
                    pobj.shSize[1] = height;
                }
                else if (shName == "CAPSULEZ")
                {
                    btScalar radius = ((btCapsuleShape*)colShape)->getRadius();
                    btScalar height = ((btCapsuleShape*)colShape)->getHalfHeight()*2.0f;
                    pobj.shSize[0] = radius;
                    pobj.shSize[1] = height;
                }
                else if (shName == "CYLINDERY")
                {
                    btVector3 size = ((btCylinderShape*)colShape)->getHalfExtentsWithoutMargin();
                    pobj.shSize = BulletToEigen(size);
                }
                else
                {
                    std::cerr << "Unknown shape tag [" << shName << "]. Creating Box instead." << std::endl;
                    pobj.sh = "BOX";
                    pobj.shSize = Eigen::Vector3d(1.0f, 1.0f, 1.0f);
                }
            }
            if (body->getInvMass() == btScalar(0.))
            {
                pobj.mass = 0.0f;
            }
            else
            {
                pobj.mass = btScalar(1.0f) / body->getInvMass();
            }
            pobj.pos = BulletToEigen(loc.getOrigin());
            pobj.rot = BulletToEigen(loc.getRotation());
            pobj.lvel = BulletToEigen(body->getLinearVelocity());
            pobj.avel = BulletToEigen(body->getAngularVelocity());
            img->addObject(pobj);
        }
    }
    
    boost::posix_time::ptime now = boost::posix_time::microsec_clock::local_time();
    long long nowMillis = (now - _programStartTime).total_milliseconds();
    
    img->setZeroTime(nowMillis);
    
    orpheus::value_specifications::ValueBag emptyBag;
    orpheus::model_training::ModelTrainer::getInstance()->addEvidence(img, emptyBag);
    
    //-------------------------------------------------------------------------------------------------------------------------------------------//
    //-------------------------------------------------------------------------------------------------------------------------------------------//
    // Create mental simulations with the current image
    
    if (!_perceptionSim || !_perceptionSim->isRunning())
    {
        if (_perceptionSim)
        {
            orpheus::simulation_engine::SimulationEngine::getInstance()->removeSimulation(_perceptionSim);
        }
    
        boost::shared_ptr<orpheus::simulation_engine::SimulationLocal> sim;
        sim = boost::shared_ptr<orpheus::simulation_engine::SimulationLocal>(new orpheus::simulation_engine::SimulationLocal(img));
        sim->setSubscriberFeedInterval(40); //for simulation viewer
        
        //---------------------------------//
        //-- manually add models for now --//
        
        /*
        boost::shared_ptr<orpheus::models::Model> physics = orpheus::model_training::ModelFactory::getInstance()->createModel("BulletPhysics");
        physics->accessPermissions().grantAll(img);
        physics->applyParameters();
        sim->addModel(physics);
        */
        for (int m=0; m<4; ++m)
        {
            boost::shared_ptr<orpheus::models::Model> model = orpheus::model_training::ModelTrainer::getInstance()->accessSession(0)->getModel(m);
            model->accessPermissions().grantAll(img);
            sim->addModel(model);
        }
        
        /*
        for (size_t j=1; j<img->size(); ++j) //skip ground
        {
            if (img->getObject(j).sh == "CAPSULEZ")
            {
                boost::shared_ptr<orpheus::models::Model> bird = orpheus::model_training::ModelFactory::getInstance()->createModel("KRLS");
                bird->accessParameters().content()["viewDistance"] = orpheus::value_specifications::ValueSpecification::Float(_birdViewDistance);
                bird->accessPermissions().grantPermission(img->getObject(j).id);
                sim->addModel(bird);
            }
        }
        */
        //---------------------------------//
        
        orpheus::simulation_engine::SimulationEngine::getInstance()->addSimulation(sim);
        sim->setStepSize(_unifiedStepSize);
        
        sim->setMaxRunTime(15.0);
        
        sim->start();
        
        _perceptionSim = sim;
    }
    
    /*
    for (int i=0; i<_nrDecisionSims; ++i)
    {
        if ((i < _decisionSims.size()) && (_decisionSims[i]->isRunning())) continue;
        
        if (_decisionSims.size() > i)
        {
            boost::posix_time::ptime now = boost::posix_time::microsec_clock::local_time();
            long long nowMillis = (now - _programStartTime).total_milliseconds();
            
            std::vector<orpheus::value_specifications::ValueBag> history = _decisionSims[i]->getSimulationControllerHistory("CatController");
            
            if (history.size() > 0 && _decisionSims[i]->accessGoal()->isSatisfied() && history[0].content()["realtimestamp"]->asLongLong() > nowMillis)
            {
                //std::cerr << "still valid successful prediction !" << std::endl;
                continue; //still valid
            }
        }
        
        boost::shared_ptr<orpheus::simulation_engine::SimulationLocal> sim;
        sim = boost::shared_ptr<orpheus::simulation_engine::SimulationLocal>(new orpheus::simulation_engine::SimulationLocal(img));
        sim->setSubscriberFeedInterval(40); //for simulation viewer
        
        //---------------------------------//
        //-- manually add models for now --//
        
        boost::shared_ptr<orpheus::models::Model> physics = orpheus::model_training::ModelFactory::getInstance()->createModel("BulletPhysics");
        physics->accessPermissions().grantAll(img);
        physics->applyParameters();
        sim->addModel(physics);
        
        for (size_t j=1; j<img->size(); ++j) //skip ground
        {
            if (img->getObject(j).sh == "CAPSULEZ")
            {
                boost::shared_ptr<orpheus::models::Model> bird = orpheus::model_training::ModelFactory::getInstance()->createModel("KRLS");
                bird->accessParameters().content()["viewDistance"] = orpheus::value_specifications::ValueSpecification::Float(_birdViewDistance);
                bird->accessPermissions().grantPermission(img->getObject(j).id);
                sim->addModel(bird);
            }
        }
        
        //---------------------------------//
        
        //add goal
        boost::shared_ptr<CatchGoal> goal = boost::shared_ptr<CatchGoal>(new CatchGoal(_numberOfEntities));
        sim->setGoal(goal);
        
        //-----------------------------------------------------------------------------------------------------------//
        
        if (_decisionSims.size() > i)
        {
            sim->transferSubscriptionsFrom(_decisionSims[i]);
            orpheus::simulation_engine::SimulationEngine::getInstance()->removeSimulation(_decisionSims[i]);
            _decisionSims[i] = sim;
        }
        else
        {
            _decisionSims.push_back(sim);
        }
        
        float rnd = ((float)rand()/RAND_MAX);
        orpheus::simulation_engine::SimulationEngine::getInstance()->addSimulation(sim);
        sim->setStepSize(_unifiedStepSize);
        
        sim->setMaxRunTime(1.0f+14.0f*rnd);
        //sim->setMaxRunTime(0.5f); //debug
        
        sim->start();
        //-----------------------------------------------------------------------------------------------------------//
    }
    */
}

//-------------------------------------------------------------------------------------------------------------------------------------------//

Eigen::Vector3d BulletPerceptionVE::BulletToEigen(btVector3 v)
{
    return Eigen::Vector3d(v.x(), v.y(), v.z());
}

Eigen::Quaterniond BulletPerceptionVE::BulletToEigen(btQuaternion q)
{
    return Eigen::Quaterniond(q.w(), q.x(), q.y(), q.z());
}

btVector3 BulletPerceptionVE::EigenToBullet(Eigen::Vector3d v)
{
    return btVector3(v.x(), v.y(), v.z());
}

btQuaternion BulletPerceptionVE::EigenToBullet(Eigen::Quaterniond q)
{
    return btQuaternion(q.x(), q.y(), q.z(), q.w());
}
