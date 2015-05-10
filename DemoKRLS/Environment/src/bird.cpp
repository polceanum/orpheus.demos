#include "bird.h"

#include <BulletCollision/NarrowPhaseCollision/btRaycastCallback.h>

Bird::Bird(btDynamicsWorld* world) : Agent(world), _viewDistance(50)
{
	_altitude = 10.0f;
    _dead = false;
    
    _useSight = true;
    
    btCapsuleShapeZ* colShape = new btCapsuleShapeZ(0.5f, 0.5f);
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
    
    startTransform.setOrigin(btVector3(btScalar(-3.0f), btScalar(10.0f), btScalar(0.0f)));
    
    //using motionstate is recommended, it provides interpolation capabilities, and only synchronizes 'active' objects
    btDefaultMotionState* myMotionState = new btDefaultMotionState(startTransform);
    btRigidBody::btRigidBodyConstructionInfo rbInfo(mass,myMotionState,colShape,localInertia);
    _body = new btRigidBody(rbInfo);
    
    //_body->setCollisionFlags(_body->getCollisionFlags() | btCollisionObject::CF_KINEMATIC_OBJECT);
    _body->setActivationState(DISABLE_DEACTIVATION);
    
    _dynamicsWorld->addRigidBody(_body);
}

Bird::~Bird()
{
	
}

void Bird::step(float dt)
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
    _angularVelocity = btVector3(0.0f, 0.0f, 0.0f);
    
    //---------------------------------------------------//
    
    _body->activate(true);
    
    _sight(dt);
    _propulsion(dt);
    _stabilizeRoll(dt);
    _goTo(btVector3(0.0f, 0.0f, 0.0f), dt);
    _holdAltitude(dt);
    
    //---------------------------------------------------//
    
    if (_dead)
    {
        //respawn
        _position = btVector3(btScalar(0.0f), btScalar(10.0f), btScalar(0.0f));
        _rotation = btQuaternion(0,0,0,1);
        _linearVelocity = btVector3(0.0f, 0.0f, 0.0f);
        _angularVelocity = btVector3(0.0f, 0.0f, 0.0f);
        _dead = false;
    }
    
    btTransform btt;
    btt.setIdentity();
    btt.setOrigin(_position);
    btt.setRotation(_rotation);
    
    _body->setWorldTransform(btt);
    _body->getMotionState()->setWorldTransform(btt);
    _body->setLinearVelocity(_linearVelocity);
    _body->setAngularVelocity(_angularVelocity);
}

void Bird::addRunAway(boost::shared_ptr<OrphyCat> cat)
{
    _toRunAwayFrom.push_back(cat);
}

void Bird::consume()
{
	_dead = true;
}

void Bird::_sight(float dt)
{
    btVector3 red(1,0,0);
    btVector3 blue(0,0,1);
    
    if (_useSight)
    {
        for (int i=0; i<_toRunAwayFrom.size(); ++i)
        {
            btVector3 from = _position+getForwardVector()*2.0f;
            btVector3 to = _toRunAwayFrom[i]->getOrigin();
            
            if ((to-from).angle(getForwardVector()) > 3.0f*M_PI/4.0f) continue;
            if ((to-from).length() > _viewDistance) continue;
            
            _debugDrawer->drawLine(from,to,btVector4(0,0,1,1));
            
            btCollisionWorld::ClosestRayResultCallback	closestResults(from,to);
            closestResults.m_flags |= btTriangleRaycastCallback::kF_FilterBackfaces;
            _dynamicsWorld->rayTest(from,to,closestResults);
            
            if (closestResults.hasHit())
            {
                btVector3 p = from.lerp(to,closestResults.m_closestHitFraction);
                _debugDrawer->drawSphere(p,1.0f,red);
                _debugDrawer->drawLine(p,p+closestResults.m_hitNormalWorld,blue);
                
                const btRigidBody* body = btRigidBody::upcast(closestResults.m_collisionObject);
                const btCollisionShape* colShape = body->getCollisionShape();
                if (!body->isStaticObject())
                {
                    if (std::string(colShape->getName()) == std::string("SPHERE"))
                    {
                        //std::cerr << "colShape: " << colShape->getName() << " OMG OMG !! TEH CAT IS HERE !!" << std::endl;
                        _avoid(p, M_PI_2, dt);
                    }
                }
            }
        }
    }
}

void Bird::_propulsion(float dt)
{
    _linearVelocity = BIRD2_MAX_SPEED*getForwardVector();
}

void Bird::_steer(float angle, float dt)
{
    btQuaternion quat = _rotation;
    btVector3 axis = getUpVector();
    
    btQuaternion quat2(axis, angle*dt);
    
    _rotation = quat2*quat;
    _rotation.normalize();
}

void Bird::_holdAltitude(float dt)
{
    btVector3 pos = _position;
    pos = pos + (_altitude-pos.getY())*dt*btVector3(0.0f, 1.0f, 0.0f);
    _position = pos;
}

void Bird::_stabilizeRoll(float dt)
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

void Bird::_avoid(btVector3 loc, float angle, float dt)
{
    btVector3 dir = (loc-_position).normalized();
    btVector3 deviation = (getUpVector()-dir).normalized();
    if (deviation.dot(getRightVector()) >= 0.0f)
    {
        _steer(-angle, dt);
    }
    else
    {
        _steer(angle, dt);
    }
}

void Bird::_goTo(btVector3 loc, float dt)
{
    btVector3 dir = (loc-_position).normalized();
    btVector3 deviation = (getUpVector()-dir).normalized();
    if (deviation.dot(getRightVector()) >= 0.0f)
    {
        _steer(M_PI_2/2.0f, dt);
    }
    else
    {
        _steer(-M_PI_2/2.0f, dt);
    }
}
