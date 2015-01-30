#ifndef AGENT2
#define AGENT2

#include "btBulletDynamicsCommon.h"
#include "GLDebugDrawer.h"

//WORLD SPACE VECTORS 
const btVector3 WORLD_UP(0, 1, 0); 
const btVector3 WORLD_FORWARD(0, 0, 1);

class Agent
{
public:
    Agent(btDynamicsWorld*);
	virtual ~Agent();
    
    virtual void setDebugDrawer(GLDebugDrawer*);
	
    virtual void step(float)=0;
    
    btVector3 getForwardVector();   //Returns local forward unit vector
    btVector3 getUpVector();        //Returns local up unit vector
    btVector3 getRightVector();
    btVector3 getOrigin();
    
    bool canSee(btVector3); //true if agent can see the specified position
	
protected:
    void _applyFriction(float dt, float linear, float angular);
    
    btDynamicsWorld* _dynamicsWorld;
    btCollisionShape* _collisionShape;
    btRigidBody* _body;
    float _fieldOfView;
    
    GLDebugDrawer* _debugDrawer;
    
    btVector3 _position;
    btQuaternion _rotation;
    btVector3 _linearVelocity;
    btVector3 _angularVelocity;
    
private:
	
};

#endif
