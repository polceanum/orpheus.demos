#include "catController.h"

#include <ValueSpecifications/valueSpecification.h>

CatController::CatController(std::string tag, boost::shared_ptr<orpheus::models::Model> target) : orpheus::simulation_engine::SimulationControllerSingle(tag, target)
{
    
}

CatController::~CatController()
{
    
}

bool CatController::mutateParameterHook(boost::shared_ptr<const orpheus::metamodel::MentalImage>)
{
    if (_targetModel->hasParameter("forward"))
    {
        float rnd;
        
        rnd = ((float)rand()/RAND_MAX);
        
        if (rnd < 0.1f)
        {
            _targetModel->accessParameters().content()["forward"] = orpheus::value_specifications::ValueSpecification::Bool(true);
        }
        else if (rnd < 0.2f)
        {
            _targetModel->accessParameters().content()["forward"] = orpheus::value_specifications::ValueSpecification::Bool(false);
        }
        else if (rnd < 0.3f)
        {
            _targetModel->accessParameters().content()["jump"] = orpheus::value_specifications::ValueSpecification::Bool(true);
        }
        else if (rnd < 0.4f)
        {
            _targetModel->accessParameters().content()["jump"] = orpheus::value_specifications::ValueSpecification::Bool(false);
        }
        else if (rnd < 0.5f)
        {
            _targetModel->accessParameters().content()["turn"] = orpheus::value_specifications::ValueSpecification::Int(-1);
        }
        else if (rnd < 0.6f)
        {
            _targetModel->accessParameters().content()["turn"] = orpheus::value_specifications::ValueSpecification::Int(0);
        }
        else if (rnd < 0.7f)
        {
            _targetModel->accessParameters().content()["turn"] = orpheus::value_specifications::ValueSpecification::Int(1);
        }
    }
    
    return true;
}
