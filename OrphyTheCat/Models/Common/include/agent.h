#ifndef AGENT2_MODEL_H
#define AGENT2_MODEL_H

#include <btBulletDynamicsCommon.h>

#include <Models/model.h>

//WORLD SPACE VECTORS 
const btVector3 WORLD_UP(0, 1, 0); 
const btVector3 WORLD_FORWARD(0, 0, 1);

class AgentPlugin : public orpheus::models::Model
{
public:
    AgentPlugin();
	virtual ~AgentPlugin();
	
    btVector3 getForwardVector();   //Returns local forward unit vector
    btVector3 getUpVector();        //Returns local up unit vector
    btVector3 getRightVector();
    
    bool canSee(btVector3); //true if agent can see the specified position
    
    //------Model interface implementation ------//
public:
	virtual void initialize()=0;
	virtual void erase()=0;
    
    virtual void applyParameters()=0;
    
protected:
    virtual void step(double)=0;
    virtual void updateFromImage(boost::shared_ptr<const orpheus::metamodel::MentalImage> img)=0;
    virtual void applyStepToImage(boost::shared_ptr<const orpheus::metamodel::MentalImage> input, boost::shared_ptr<orpheus::metamodel::MentalImage> output)=0;
	//-------------------------------------------//
	
protected:
    void _applyFriction(float dt, float linear, float angular);
    
    float _fieldOfView;
    
    btVector3 _position;
    btQuaternion _rotation;
    btVector3 _linearVelocity;
    btVector3 _angularVelocity;
    
private:
	
};

#endif
