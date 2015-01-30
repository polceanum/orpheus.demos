#ifndef CATCH_GOAL_H
#define CATCH_GOAL_H

#include <GoalSystem/goal.h>

#include <string>

class CatchGoal : public orpheus::goal_system::Goal
{
public:
	CatchGoal(int nrEntities);
	virtual ~CatchGoal();
	
    virtual void update(boost::shared_ptr<const orpheus::metamodel::MentalImage>);
	
protected:
    
    
private:
    int _nrEntities;
	
};

#endif
