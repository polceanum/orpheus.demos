#include "orphyCat.h"

#include "bird.h"

#include <LinearMath/btDefaultMotionState.h>

#include <boost/date_time/posix_time/posix_time.hpp>

OrphyCat::OrphyCat(btDynamicsWorld* world) : Agent(world)
{
    btSphereShape* colShape = new btSphereShape(1.0f); //btBoxShape(btVector3(1.0f,1.0f,1.0f));
    _collisionShape = colShape;

    /// Create Dynamic Objects
    btTransform startTransform;
    startTransform.setIdentity();

    btScalar mass(1.f);

    //rigidbody is dynamic if and only if mass is non zero, otherwise static
    bool isDynamic = (mass != 0.f);

    btVector3 localInertia(0,0,0);
    if (isDynamic)
        colShape->calculateLocalInertia(mass,localInertia);
    
    startTransform.setOrigin(btVector3(btScalar(0.0f), btScalar(1.0f), btScalar(0.0f)));
    
    //using motionstate is recommended, it provides interpolation capabilities, and only synchronizes 'active' objects
    btDefaultMotionState* myMotionState = new btDefaultMotionState(startTransform);
    btRigidBody::btRigidBodyConstructionInfo rbInfo(mass,myMotionState,colShape,localInertia);
    _body = new btRigidBody(rbInfo);
    
    _body->setActivationState(DISABLE_DEACTIVATION);
    
    _body->setFriction(0.0f);
    
    _dynamicsWorld->addRigidBody(_body);
    
    _lastTimeFollowedCmd = 0ll;
}

OrphyCat::~OrphyCat()
{
    
}

void OrphyCat::addBird(boost::shared_ptr<Bird> bird)
{
	_birds.push_back(bird);
}

void OrphyCat::setCommands(std::vector<CatCommand> cmds)
{
	_commands = cmds;
}

bool OrphyCat::hasCommands()
{
    return (_commands.size() > 0);
}

void OrphyCat::setBeginningOfTime(boost::posix_time::ptime time)
{
    _beginningOfTime = time;
}

void OrphyCat::step(float dt)
{
    btTransform loc;
    loc.setIdentity();
    
    if (_body && _body->getMotionState())
    {
        _body->getMotionState()->getWorldTransform(loc);
    }
    else if (_body)
    {
        loc = _body->getWorldTransform();
    }
    
    _position = loc.getOrigin();
    _rotation = loc.getRotation();
    _linearVelocity = _body->getLinearVelocity();
    _angularVelocity = btVector3(0,0,0);
    
    //---------------------------------------------------//
    
	_body->activate(true);
	
    while ((_commands.size()>0) && (_commands[0].timestamp <= _lastTimeFollowedCmd))
    {
        _commands.erase(_commands.begin());
    }
    
	if (_commands.size() > 0)
	{
        boost::posix_time::ptime now = boost::posix_time::microsec_clock::local_time();
        long long nowMillis = (now - _beginningOfTime).total_milliseconds();
        
        //std::cerr << "checking cmd vt = " << _commands[0].timestamp << " at rt=" << nowMillis << std::endl;
        if (_commands[0].timestamp < nowMillis)
        {
            _lastTimeFollowedCmd = _commands[0].timestamp;
            //std::cerr << "executing cmd vt=" << _commands[0].timestamp << " at rt=" << nowMillis << std::endl;
            if (_commands[0].forward)
            {
                _propulsion(dt);
            }
            else
            {
                _linearVelocity.setX(0.0f);
                _linearVelocity.setZ(0.0f);
            }
            
            if (_commands[0].jump)
            {
                _jump(true, dt);
            }
            else
            {
                _jump(false,dt);
            }
            
            if (_commands[0].turn > 0)
            {
                _steer(M_PI/2.0f, dt);
            }
            else if (_commands[0].turn < 0)
            {
                _steer(-M_PI/2.0f, dt);
            }
            
            _commands.erase(_commands.begin());
        }
	}
    else
    {
        _jump(false, dt);
        _linearVelocity.setX(0.0f);
        _linearVelocity.setZ(0.0f);
    }
    
    _stabilizeUp(dt);
    _eat(dt);
    
    //---------------------------------------------------//
    
    btTransform btt;
    btt.setIdentity();
    btt.setOrigin(_position);
    btt.setRotation(_rotation);
    
    _body->setWorldTransform(btt);
    _body->getMotionState()->setWorldTransform(btt);
    _body->setLinearVelocity(_linearVelocity);
    _body->setAngularVelocity(_angularVelocity);
}

void OrphyCat::_propulsion(float dt)
{
    _linearVelocity = CAT_MAX_SPEED*getForwardVector();
}

void OrphyCat::_steer(float angle, float dt)
{
    btQuaternion quat = _rotation;
    btVector3 axis = getUpVector();
    
    btQuaternion quat2(axis, angle*dt);
    
    _rotation = quat2*quat;
    _rotation.normalize();
}

void OrphyCat::_stabilizeUp(float dt)
{
    btQuaternion quat = _rotation;
    btVector3 torqueVector = getUpVector().cross(btVector3(0.0f, 1.0f, 0.0f));
    float angle = getUpVector().angle(btVector3(0.0f, 1.0f, 0.0f));
    btVector3 axis = torqueVector.normalized();
    if (axis.length() != axis.length()) //in case of exactly correct position, torque vector becomes 0, therefore the normalization is NaN.
    {
        axis = btVector3(1.0f, 0.0f, 0.0f);
    }
    
    btQuaternion quat2 = btQuaternion(axis, angle*dt*10);
    
    _rotation = quat2*quat;
    _rotation.normalize();
}

void OrphyCat::_jump(bool j, float dt)
{
    btVector3 pos = _position;
    if (j)
    {
        pos.setY(10.0f);
    }
    else
    {
        pos.setY(1.0f);
    }
    _position = pos;
}

void OrphyCat::_eat(float dt)
{
    if (_birds.size()==0) return;
    
    for (int i=0; i<_birds.size(); ++i)
    {
        btVector3 toTarget = _birds[i]->getOrigin() - getOrigin();
        float dist = toTarget.length();
        
        if (dist < 5.0f)
        {
            _birds[i]->consume();
            std::cerr << "Yummy !!" << std::endl;
            
            btVector3 birdPos = _birds[i]->getOrigin();
            btVector3 birdFor = _birds[i]->getForwardVector();
            
            //FILE* yummyFile = fopen("../TrajectoryPlotter/yummy.txt", "a+");
            //fprintf(yummyFile, "%f %f %f %f %f %f\n", birdPos.x(), birdPos.y(), birdPos.z(), birdFor.x(), birdFor.y(), birdFor.z());
            //fclose(yummyFile);
        }
    }
}
