#ifndef BULLET_PERCEPTION_VE_ORPHY2_H
#define BULLET_PERCEPTION_VE_ORPHY2_H

#include "Models/model.h"
#include "orphyCat.h"
#include "bird.h"
#include "SimulationEngine/simulation.h"

#ifdef _WINDOWS
#include "Win32DemoApplication.h"
#define PlatformDemoApplication Win32DemoApplication
#else
#include "GlutDemoApplication.h"
#define PlatformDemoApplication GlutDemoApplication
#endif

#include "LinearMath/btAlignedObjectArray.h"
#include <string>

class btBroadphaseInterface;
class btCollisionShape;
class btOverlappingPairCache;
class btCollisionDispatcher;
class btConstraintSolver;
struct btCollisionAlgorithmCreateFunc;
class btDefaultCollisionConfiguration;

//-----------------------------------------------------------------//

class BulletPerceptionVE : public PlatformDemoApplication
{
public:
	BulletPerceptionVE(float);
	virtual ~BulletPerceptionVE();
	
	//------Model interface implementation ------//
	virtual void initialize();
	virtual void erase();
	virtual void reset(); //erase+initialize
	virtual void step(float dt);
	//-------------------------------------------//
    
    void takeDecision();
    
    virtual void buildPerception();
	
	virtual void step(float dt, bool display);
	
	virtual void initPhysics();
	
	void createScene();
    
	virtual void clientMoveAndDisplay();

	virtual void displayCallback();
    
    int getNrOfBirds() { return _nrOfBirds; }
    int getNrOfObstacles() { return _nrOfObstacles; }
	
    Eigen::Vector3d BulletToEigen(btVector3);
    Eigen::Quaterniond BulletToEigen(btQuaternion);
    btVector3 EigenToBullet(Eigen::Vector3d);
    btQuaternion EigenToBullet(Eigen::Quaterniond);
	
protected:

private:
	//keep the collision shapes, for deletion/cleanup
	btAlignedObjectArray<btCollisionShape*>	m_collisionShapes;

	btBroadphaseInterface*	m_broadphase;

	btCollisionDispatcher*	m_dispatcher;

	btConstraintSolver*	m_solver;

	btDefaultCollisionConfiguration* m_collisionConfiguration;
    
    float _perceptionDelay;
    boost::posix_time::ptime _lastPerception;
    float _unifiedStepSize;
    
    //--------------------------------------------------------
    boost::shared_ptr<OrphyCat> _orphy;
    std::vector<boost::shared_ptr<Bird> > _birds;
    //--------------------------------------------------------
    
    std::vector<boost::shared_ptr<orpheus::simulation_engine::Simulation> > _decisionSims;
    std::vector<bool> _decisionChecked;
    bool _foundDecision;
    
    boost::posix_time::ptime _programStartTime;
    int _nrOfBirds;
    int _nrOfObstacles;
    bool _boxObstacles;
    int _numberOfEntities;
    int _nrDecisionSims;
    float _birdViewDistance;
};

#endif //BASIC_DEMO_H

