#include "agent.h"

#include <LinearMath/btDefaultMotionState.h>

AgentPlugin::AgentPlugin() : orpheus::models::Model()
{
    _fieldOfView = M_PI/6.0;
}

AgentPlugin::~AgentPlugin()
{
    
}

//Returns local forward vector of bird 
btVector3 AgentPlugin::getForwardVector()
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
btVector3 AgentPlugin::getUpVector()
{
    btVector3 localUpVector;
    btTransform trans;
    trans.setIdentity();
    trans.setOrigin(_position);
    trans.setRotation(_rotation);
    localUpVector = (trans * WORLD_UP - _position);
    return localUpVector.normalized();
}

btVector3 AgentPlugin::getRightVector()
{
    btVector3 forward = getForwardVector();
    btVector3 up = getUpVector();
    
    return (forward.cross(up)).normalized();
}

bool AgentPlugin::canSee(btVector3 pos)
{
    btVector3 toTarget = pos - _position;
    
    float dot = getForwardVector().dot(toTarget.normalized());
    
    return (acos(dot) < _fieldOfView);
}

void AgentPlugin::_applyFriction(float dt, float linearFriction, float angularFriction)
{
    btVector3 vel;
    
    vel = _linearVelocity;
    vel = vel * linearFriction;
    _linearVelocity = vel;
    
    vel = _angularVelocity;
    vel = vel * angularFriction;
    _angularVelocity = vel;
}
