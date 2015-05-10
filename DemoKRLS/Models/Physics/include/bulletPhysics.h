#ifndef BULLET_SIMULATION_H
#define BULLET_SIMULATION_H

#include "Models/model.h"

#include <BulletDynamics/Dynamics/btRigidBody.h>
#include <BulletDynamics/Dynamics/btDiscreteDynamicsWorld.h>
#include <LinearMath/btAlignedObjectArray.h>
#include <string>
#include <map>

class btBroadphaseInterface;
class btCollisionShape;
class btOverlappingPairCache;
class btCollisionDispatcher;
class btConstraintSolver;
struct btCollisionAlgorithmCreateFunc;
class btDefaultCollisionConfiguration;

//-----------------------------------------------------------------//

class BulletPhysicsPlugin : public orpheus::models::Model
{
public:
	BulletPhysicsPlugin();
	virtual ~BulletPhysicsPlugin();
	
	//------Model interface implementation ------//
public:
	virtual void initialize();
	virtual void erase();
    
    virtual void applyParameters();
    
    virtual boost::shared_ptr<Model> copy() const;
    
    virtual void learn(boost::shared_ptr<const orpheus::metamodel::MentalImage>, boost::shared_ptr<const orpheus::metamodel::MentalImage>, const orpheus::value_specifications::ValueBag&);
    
protected:
    virtual void step(double dt);
    virtual void updateFromImage(boost::shared_ptr<const orpheus::metamodel::MentalImage> img);
    virtual void applyStepToImage(boost::shared_ptr<const orpheus::metamodel::MentalImage> input, boost::shared_ptr<orpheus::metamodel::MentalImage> output);
	//-------------------------------------------//
	
public:
    void createGround();
    btRigidBody* createRigidBody(btTransform, std::string, btVector3, float);

protected:
	float _simSpeedMultiplier;
	int _maxSubSteps;
    std::map<boost::uuids::uuid, btRigidBody*> _perceptionToBullet;
    std::map<btRigidBody*, boost::uuids::uuid> _bulletToPerception;

private:
	//keep the collision shapes, for deletion/cleanup
    btDiscreteDynamicsWorld* m_dynamicsWorld;
    
	btAlignedObjectArray<btCollisionShape*>	m_collisionShapes;

	btBroadphaseInterface*	m_broadphase;

	btCollisionDispatcher*	m_dispatcher;

	btConstraintSolver*	m_solver;

	btDefaultCollisionConfiguration* m_collisionConfiguration;
};

extern "C"
orpheus::models::Model * createObject();

#endif

