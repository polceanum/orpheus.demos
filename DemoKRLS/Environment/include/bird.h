#ifndef BIRD2
#define BIRD2

#include "btBulletDynamicsCommon.h"

#include "agent.h"
#include "orphyCat.h"

#include "boost/shared_ptr.hpp"
#include <vector>

#define BIRD2_MAX_SPEED 30.0f

class Bird : public Agent
{
public:
	Bird(btDynamicsWorld*);
	virtual ~Bird();
    
    void setViewDistance(float d) { _viewDistance = d; }
    
    virtual void step(float);
    
    void addRunAway(boost::shared_ptr<OrphyCat>);
    
    void consume();
    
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
    bool _dead;
    std::vector<boost::shared_ptr<OrphyCat> > _toRunAwayFrom;
	bool _useSight;
    float _viewDistance;
};

#endif
