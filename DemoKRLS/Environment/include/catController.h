#ifndef CAT_CONTROLLER_H
#define CAT_CONTROLLER_H

#include <SimulationEngine/simulationControllerSingle.h>
#include <Models/model.h>
#include <Metamodel/mentalImage.h>

#include <vector>


class CatController : public orpheus::simulation_engine::SimulationControllerSingle
{
public:
	CatController(std::string tag, boost::shared_ptr<orpheus::models::Model> target);
	virtual ~CatController();
    
    bool mutateParameterHook(boost::shared_ptr<const orpheus::metamodel::MentalImage>);
    
protected:
    
private:
    
};

#endif
