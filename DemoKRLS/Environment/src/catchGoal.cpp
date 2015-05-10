#include "catchGoal.h"


CatchGoal::CatchGoal(int nrEntities) : orpheus::goal_system::Goal(), _nrEntities(nrEntities)
{
	
}

CatchGoal::~CatchGoal()
{
	
}

void CatchGoal::update(boost::shared_ptr<const orpheus::metamodel::MentalImage> img)
{
    //Cat test: test if bird is eaten !
    if (img->size() < _nrEntities)
    {
        //std::cerr << "Goal satisfaction !" << std::endl;
        
        setSatisfaction(1.0);
        
        _abortSimulation = true;
    }
}
