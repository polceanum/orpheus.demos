#include "agent.h"

#include "LinearMath/btDefaultMotionState.h"

#include <iostream>

Agent::Agent(btDynamicsWorld* world)
{
    _dynamicsWorld = world;
    _fieldOfView = M_PI/6.0f;
}

Agent::~Agent()
{
    if (_body && _body->getMotionState())
    {
        delete _body->getMotionState();
    }
    _dynamicsWorld->removeCollisionObject( _body );
    delete _body;
    
    delete _collisionShape;
}

void Agent::setDebugDrawer(GLDebugDrawer* dbg)
{
    _debugDrawer = dbg;
}

//Returns local forward vector of bird 
btVector3 Agent::getForwardVector()
{
    btVector3 localForwardVector;
    btTransform trans;
    trans.setIdentity();
    trans.setOrigin(_position);
    trans.setRotation(_rotation);
    localForwardVector = (trans * WORLD_FORWARD - _position);
    return localForwardVector.normalized();
} 

//Returns local up vector of bird 
btVector3 Agent::getUpVector()
{
    btVector3 localUpVector;
    btTransform trans;
    trans.setIdentity();
    trans.setOrigin(_position);
    trans.setRotation(_rotation);
    localUpVector = (trans * WORLD_UP - _position);
    return localUpVector.normalized();
}

btVector3 Agent::getRightVector()
{
    btVector3 forward = getForwardVector();
    btVector3 up = getUpVector();
    
    return (forward.cross(up)).normalized();
}

btVector3 Agent::getOrigin()
{
    return _body->getWorldTransform().getOrigin();
}

bool Agent::canSee(btVector3 pos)
{
    btVector3 toTarget = pos - _body->getWorldTransform().getOrigin();
    
    float dot = getForwardVector().dot(toTarget.normalized());
    
    return (acos(dot) < _fieldOfView);
}

void Agent::_applyFriction(float dt, float linearFriction, float angularFriction)
{
    btVector3 vel;
    
    vel = _body->getLinearVelocity();
    vel = vel * linearFriction;
    _body->setLinearVelocity(vel);
    
    vel = _body->getAngularVelocity();
    vel = vel * angularFriction;
    _body->setAngularVelocity(vel);
}
