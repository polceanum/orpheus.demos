#ifndef BIRD2_MODEL_H
#define BIRD2_MODEL_H

#include "agent.h"
#include "visionTest.h"

#include <btBulletDynamicsCommon.h>

#include <boost/shared_ptr.hpp>
#include <vector>

#define BIRD2_MAX_SPEED 30.0f

class BirdPlugin : public AgentPlugin
{
public:
	BirdPlugin();
	virtual ~BirdPlugin();
    
    //------Model interface implementation ------//
public:
	virtual void initialize();
	virtual void erase();
    
    virtual void applyParameters();
    
    virtual boost::shared_ptr<Model> copy() const;
    
protected:
    virtual void step(double dt);
    virtual void updateFromImage(boost::shared_ptr<const orpheus::metamodel::MentalImage> img);
    virtual void applyStepToImage(boost::shared_ptr<const orpheus::metamodel::MentalImage> input, boost::shared_ptr<orpheus::metamodel::MentalImage> output);
	//-------------------------------------------//
    
protected:
    void _sight(float);
    void _propulsion(float);
    void _steer(float, float);
    void _holdAltitude(float);
    void _stabilizeRoll(float);
    void _avoid(btVector3, float, float);
    void _goTo(btVector3, float);
	
private:
    float _altitude;
    std::vector<boost::uuids::uuid> _runAwayIds;
    std::vector<btVector3> _runAwayLocations;
    
    boost::shared_ptr<VisionTest> _visionTest;
    bool _useSight;
    bool _need;
	
};

extern "C"
orpheus::models::Model * createObject();

#endif
