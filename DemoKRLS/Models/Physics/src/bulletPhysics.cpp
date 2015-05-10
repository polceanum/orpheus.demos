#include "bulletPhysics.h"
#include "convert.h"

#include "btBulletDynamicsCommon.h"

#include <ValueSpecifications/valueSpecification.h>
#include <Metamodel/mentalImage.h>

#include "LinearMath/btAabbUtil2.h"

#include "Tools/base64.h"
#include <iostream>

#include <boost/date_time/posix_time/posix_time.hpp>
#include <boost/uuid/uuid_io.hpp>
#include <boost/thread/thread.hpp>


///The MyOverlapCallback is used to show how to collect object that overlap with a given bounding box defined by aabbMin and aabbMax. 
///See m_dynamicsWorld->getBroadphase()->aabbTest.
struct MyOverlapCallback: public btBroadphaseAabbCallback
{
	btVector3 m_queryAabbMin;
	btVector3 m_queryAabbMax;
	
	int m_numOverlap;
	MyOverlapCallback(const btVector3& aabbMin, const btVector3& aabbMax ) : m_queryAabbMin(aabbMin),m_queryAabbMax(aabbMax),m_numOverlap(0)	{}
	virtual bool	process(const btBroadphaseProxy* proxy)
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

//----------------------------------------------------------------------------------------------------------------------------------------//
//public:

BulletPhysicsPlugin::BulletPhysicsPlugin() : Model()
{
    m_dynamicsWorld = 0; 
    m_broadphase = 0;
    m_dispatcher = 0;
    m_solver = 0;
    m_collisionConfiguration = 0;
    
	_simSpeedMultiplier = 1.0f;
	_maxSubSteps = 3;
    
    //create parameters
    orpheus::value_specifications::ValueBag &params = accessParameters();
    params.content()["gravityX"] = orpheus::value_specifications::ValueSpecification::Float(0.0f);
    params.content()["gravityY"] = orpheus::value_specifications::ValueSpecification::Float(-10.0f);
    params.content()["gravityZ"] = orpheus::value_specifications::ValueSpecification::Float(0.0f);
    params.content()["linearDamping"] = orpheus::value_specifications::ValueSpecification::Float(0.0f);
    params.content()["angularDamping"] = orpheus::value_specifications::ValueSpecification::Float(0.0f);
}

BulletPhysicsPlugin::~BulletPhysicsPlugin()
{
	erase();
}

void BulletPhysicsPlugin::learn(boost::shared_ptr<const orpheus::metamodel::MentalImage>, boost::shared_ptr<const orpheus::metamodel::MentalImage>, const orpheus::value_specifications::ValueBag&)
{

}

void BulletPhysicsPlugin::initialize()
{
	///collision configuration contains default setup for memory, collision setup
	m_collisionConfiguration = new btDefaultCollisionConfiguration();
	//m_collisionConfiguration->setConvexConvexMultipointIterations();

	///use the default collision dispatcher. For parallel processing you can use a diffent dispatcher (see Extras/BulletMultiThreaded)
	m_dispatcher = new	btCollisionDispatcher(m_collisionConfiguration);

	m_broadphase = new btDbvtBroadphase();

	///the default constraint solver. For parallel processing you can use a different solver (see Extras/BulletMultiThreaded)
	btSequentialImpulseConstraintSolver* sol = new btSequentialImpulseConstraintSolver;
	m_solver = sol;

	m_dynamicsWorld = new btDiscreteDynamicsWorld(m_dispatcher,m_broadphase,m_solver,m_collisionConfiguration);
    
    orpheus::value_specifications::ValueBag &params = accessParameters();
    
    m_dynamicsWorld->setGravity(btVector3(params.content()["gravityX"]->asFloat(),params.content()["gravityY"]->asFloat(),params.content()["gravityZ"]->asFloat()));
    
    createGround();
}

void BulletPhysicsPlugin::applyParameters()
{
    if (m_dynamicsWorld)
    {
        orpheus::value_specifications::ValueBag &params = accessParameters();
        m_dynamicsWorld->setGravity(btVector3(params.content()["gravityX"]->asFloat(),params.content()["gravityY"]->asFloat(),params.content()["gravityZ"]->asFloat()));
    }
}

boost::shared_ptr<orpheus::models::Model> BulletPhysicsPlugin::copy() const
{
    boost::shared_ptr<BulletPhysicsPlugin> copy = boost::shared_ptr<BulletPhysicsPlugin>(new BulletPhysicsPlugin());
    copy->accessParameters() = getParameters().copy();
    return copy;
}

void BulletPhysicsPlugin::updateFromImage(boost::shared_ptr<const orpheus::metamodel::MentalImage> img)
{
    std::map<boost::uuids::uuid, bool> updated;
    
    for (std::size_t i=1; i<img->size(); ++i) //skip the first, the ground!
    {
        const orpheus::metamodel::MentalEntity &pobj = img->getObject(i);
        btTransform btt;
        btt.setIdentity();
        btt.setOrigin(EigenToBullet(pobj.pos));
        btt.setRotation(EigenToBullet(pobj.rot));
        
        btRigidBody* body;
        
        std::map<boost::uuids::uuid, btRigidBody*>::iterator found;
        found = _perceptionToBullet.find(pobj.id);
        if (found != _perceptionToBullet.end())
        {
            body = found->second;
            
            m_dynamicsWorld->removeRigidBody(body);
            if (body->getMotionState())
			{
                body->getMotionState()->setWorldTransform(btt);
			}
            body->setWorldTransform(btt);
            
            updated[pobj.id]=true;
            
            //std::cerr << "updated old body " << pobj.id << std::endl;
        }
        else
        {
            btDefaultMotionState* ms = new btDefaultMotionState(btt);
            body = createRigidBody(btt, pobj.sh, EigenToBullet(pobj.shSize), pobj.mass);
            if (body->getMotionState())
            {
                delete body->getMotionState();
            }
            body->setMotionState(ms);
            _perceptionToBullet[pobj.id] = body;
            _bulletToPerception[body] = pobj.id;
            updated[pobj.id]=true;
            //std::cerr << "created new body " << pobj.id << std::endl;
        }
        body->setLinearVelocity(EigenToBullet(pobj.lvel));
        body->setAngularVelocity(EigenToBullet(pobj.avel));
        
        orpheus::value_specifications::ValueBag &params = accessParameters();
        body->setDamping(params.content()["linearDamping"]->asFloat(), params.content()["angularDamping"]->asFloat());
        
        body->activate(true);
        
        m_dynamicsWorld->addRigidBody(body);
    }
    
    //remove objects which are not contained anymore by the image
    bool repeatSearch = true;
    while (repeatSearch)
    {
        repeatSearch = false;
        std::map<boost::uuids::uuid, btRigidBody*>::iterator itr;
        for(itr = _perceptionToBullet.begin(); itr != _perceptionToBullet.end(); /*avoiding trouble while deleting from map*/)
        {
            //cout << "Key: " << (*itr).first << " Value: " << (*itr).second;
            std::map<boost::uuids::uuid, bool>::iterator foundUpdated;
            foundUpdated = updated.find(itr->first);
            if ((foundUpdated == updated.end()) || (foundUpdated->second == false))
            {
                //delete obj
                btRigidBody* body = itr->second;
                if (body && body->getMotionState())
                {
                    delete body->getMotionState();
                }
                m_dynamicsWorld->removeRigidBody(body );
                _perceptionToBullet.erase(itr++);
                _bulletToPerception.erase(body);
                delete body;
                repeatSearch = true;
                //std::cerr << "BulletPhysicsPlugin::updateFromImage REMOVED OBJECT !" << std::endl;
            }
            else
            {
                ++itr;
            }
        }
    }
    
}

void BulletPhysicsPlugin::applyStepToImage(boost::shared_ptr<const orpheus::metamodel::MentalImage> input, boost::shared_ptr<orpheus::metamodel::MentalImage> output)
{
    if (m_dynamicsWorld)
	{
		for (int i=1; i<m_dynamicsWorld->getNumCollisionObjects(); ++i)
		{
			btCollisionObject* obj = m_dynamicsWorld->getCollisionObjectArray()[i];
			btRigidBody* body = btRigidBody::upcast(obj);
            
            boost::uuids::uuid objId = _bulletToPerception[body]; //_bulletToPerception.at(body); ---- warning ! phantom object because of the ground issue in bullet !
            
            if (!accessPermissions().hasPermission(objId)) continue;
            
            btTransform loc;
            loc.setIdentity();
            
			if (body && body->getMotionState())
			{
                body->getMotionState()->getWorldTransform(loc);
			}
            else if (body)
            {
                loc = obj->getWorldTransform();
            }
            
            if (output->contains(objId))
            {
                const orpheus::metamodel::MentalEntity &pin = input->getObject(objId);
                orpheus::metamodel::MentalEntity &pout = output->accessObject(objId);
                pout.pos += (BulletToEigen(loc.getOrigin())-pin.pos);
                
                btQuaternion quat = loc.getRotation().normalized();
                quat *= (EigenToBullet(pin.rot)).inverse();
                quat.normalize();
                quat *= (EigenToBullet(pout.rot));
                quat.normalize();
                pout.rot = BulletToEigen(quat);
                
                pout.lvel += (BulletToEigen(body->getLinearVelocity())-pin.lvel);
                pout.avel += (BulletToEigen(body->getAngularVelocity())-pin.avel);
                //std::cerr << "BulletPhysicsPlugin::applyStepToImage object exists, updating" << std::endl;
                
                //std::cerr << "before: " << pin.pos.x() << " " << pin.pos.y() << " " << pin.pos.z() << std::endl;
                //std::cerr << "after: " << pout.pos.x() << " " << pout.pos.y() << " " << pout.pos.z() << std::endl;
                
                //std::cerr << "after bullet: " << pout.pos.x() << " " << pout.pos.y() << " " << pout.pos.z() << std::endl;
                //std::cerr << "after bullet: " << pout.lvel.x() << " " << pout.lvel.y() << " " << pout.lvel.z() << std::endl;
            }
            else
            {
                orpheus::metamodel::MentalEntity pout;
                pout.id = objId;
                pout.pos = BulletToEigen(loc.getOrigin());
                pout.rot = BulletToEigen(loc.getRotation());
                pout.lvel = BulletToEigen(body->getLinearVelocity());
                pout.avel = BulletToEigen(body->getAngularVelocity());
                output->addObject(pout);
                //std::cerr << "BulletPhysicsPlugin::applyStepToImage object doesn't exist, creating" << std::endl;
            }
		}
	}
}

void BulletPhysicsPlugin::step(double dt)
{
    ///step the simulation
	if (m_dynamicsWorld)
	{
		m_dynamicsWorld->stepSimulation(dt, 200);

		btVector3 aabbMin(1,1,1);
		btVector3 aabbMax(2,2,2);

		MyOverlapCallback aabbOverlap(aabbMin,aabbMax);
		m_dynamicsWorld->getBroadphase()->aabbTest(aabbMin,aabbMax,aabbOverlap);
		
		//if (aabbOverlap.m_numOverlap)
		//	printf("#aabb overlap = %d\n", aabbOverlap.m_numOverlap);
	}
}


void BulletPhysicsPlugin::createGround()
{
    ///create a few basic rigid bodies
	btBoxShape* groundShape = new btBoxShape(btVector3(btScalar(500.),btScalar(50.),btScalar(500.)));
	
	m_collisionShapes.push_back(groundShape);

	btTransform groundTransform;
	groundTransform.setIdentity();
	groundTransform.setOrigin(btVector3(0,-50,0));
	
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
        
        body->setActivationState(DISABLE_DEACTIVATION);

		//add the body to the dynamics world
        m_dynamicsWorld->addRigidBody(body);
	}
}

btRigidBody* BulletPhysicsPlugin::createRigidBody(btTransform transform, std::string shapeType, btVector3 shSize, float objMass)
{
    btCollisionShape* colShape;
    if (shapeType == "BOX")
    {
        colShape = new btBoxShape(btVector3(shSize.getX(),shSize.getY(),shSize.getZ()));
    }
    else if (shapeType == "SPHERE")
    {
        colShape = new btSphereShape(shSize.getX());
    }
    else if (shapeType == "CONE")
    {
        colShape = new btConeShape(shSize.getX(), shSize.getY());
    }
    else if (shapeType == "CAPSULESHAPE")
    {
        colShape = new btCapsuleShape(shSize.getX(), shSize.getY());
    }
    else if (shapeType == "CAPSULEX")
    {
        colShape = new btCapsuleShapeX(shSize.getX(), shSize.getY());
    }
    else if (shapeType == "CAPSULEZ")
    {
        colShape = new btCapsuleShapeZ(shSize.getX(), shSize.getY());
    }
    else if (shapeType == "CYLINDERY")
    {
        colShape = new btCylinderShape(btVector3(shSize.getX(), shSize.getY(), shSize.getZ()));
    }
    else
    {
        std::cerr << "Unknown shape tag [" << shapeType << "]. Creating Box instead." << std::endl;
        colShape = new btBoxShape(btVector3(1,1,1));
    }
    
    m_collisionShapes.push_back(colShape);
    
    btScalar	mass(objMass);
    //rigidbody is dynamic if and only if mass is non zero, otherwise static
    bool isDynamic = (mass != 0.f);
    
    btVector3 localInertia(0,0,0);
    if (isDynamic)
        colShape->calculateLocalInertia(mass,localInertia);
    
    //using motionstate is recommended, it provides interpolation capabilities, and only synchronizes 'active' objects
    btDefaultMotionState* myMotionState = new btDefaultMotionState(transform);
    btRigidBody::btRigidBodyConstructionInfo rbInfo(mass,myMotionState,colShape,localInertia);
    btRigidBody* body = new btRigidBody(rbInfo);
    
    //std::cerr << "Obj velocity: " << body->getLinearVelocity().x() << " " << body->getLinearVelocity().y() << " " << body->getLinearVelocity().z() << std::endl;
    
    body->setActivationState(DISABLE_DEACTIVATION);
    
    body->setFriction(0.0f);
    
    return body;
}

void BulletPhysicsPlugin::erase()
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
    
    _perceptionToBullet.clear();
    _bulletToPerception.clear();
}

//-------------------------------------------//

orpheus::models::Model * createObject()
{
    return new BulletPhysicsPlugin();
}
