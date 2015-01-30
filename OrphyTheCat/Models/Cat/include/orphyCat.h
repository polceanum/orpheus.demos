#ifndef ORPHY_CAT2_MODEL_H
#define ORPHY_CAT2_MODEL_H

#include "agent.h"

#include <btBulletDynamicsCommon.h>

#define CAT_MAX_SPEED 20.0f

class OrphyCatPlugin : public AgentPlugin
{
public:
    OrphyCatPlugin();
	virtual ~OrphyCatPlugin();
    
    //------Model interface implementation ------//
public:
	virtual void initialize();
	virtual void erase();
    
    virtual void applyParameters();
    
    virtual boost::shared_ptr<orpheus::models::Model> copy() const;
    
protected:
    virtual void step(double dt);
    virtual void updateFromImage(boost::shared_ptr<const orpheus::metamodel::MentalImage> img);
    virtual void applyStepToImage(boost::shared_ptr<const orpheus::metamodel::MentalImage> input, boost::shared_ptr<orpheus::metamodel::MentalImage> output);
	//-------------------------------------------//
    
protected:
    void _propulsion(float);
    void _steer(float, float);
    void _stabilizeUp(float);
    void _jump(bool, float);
    void _eat(float);
	
private:
    std::vector<boost::uuids::uuid> _birdsIds;
    std::vector<btVector3> _birdsPositions;
    std::vector<boost::uuids::uuid> _eatenFood;
	
};

extern "C"
orpheus::models::Model * createObject();

#endif
