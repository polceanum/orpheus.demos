#ifndef ORPHY_CAT2
#define ORPHY_CAT2

#include "btBulletDynamicsCommon.h"

#include "agent.h"

#include <boost/date_time/posix_time/posix_time.hpp>
#include <boost/shared_ptr.hpp>

#include <vector>

#define CAT_MAX_SPEED 20.0f

class Bird;

class CatCommand
{
public:
	bool forward;
	bool jump;
	int turn;
    long timestamp;
};

class OrphyCat : public Agent
{
public:
    OrphyCat(btDynamicsWorld*);
	virtual ~OrphyCat();
    
    virtual void step(float);
    
    void addBird(boost::shared_ptr<Bird>);
    
    void setCommands(std::vector<CatCommand>);
    bool hasCommands();
    
    void setBeginningOfTime(boost::posix_time::ptime time);
	
protected:
    void _propulsion(float);
    void _steer(float, float);
    void _stabilizeUp(float);
    void _jump(bool, float);
    void _eat(float);
	
private:
    std::vector<boost::shared_ptr<Bird> > _birds;
    std::vector<CatCommand> _commands;
    long long _lastTimeFollowedCmd;
    
    boost::posix_time::ptime _beginningOfTime;
	
};

#endif
