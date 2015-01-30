#include "bird.h"
#include "convert.h"

#include <boost/uuid/uuid_io.hpp>

#include <ValueSpecifications/valueSpecification.h>

BirdPlugin::BirdPlugin() : AgentPlugin()
{
	_altitude = 10.0f;
    
    _useSight = true;
    _need = false;
    
    orpheus::value_specifications::ValueBag &params = accessParameters();
    params.content()["viewDistance"] = orpheus::value_specifications::ValueSpecification::Float(50.0f); //default value
}

BirdPlugin::~BirdPlugin()
{
	
}

void BirdPlugin::initialize()
{
    _visionTest = boost::shared_ptr<VisionTest>(new VisionTest());
}

void BirdPlugin::erase()
{
    
}

void BirdPlugin::applyParameters()
{
    
}

boost::shared_ptr<orpheus::models::Model> BirdPlugin::copy() const
{
    boost::shared_ptr<BirdPlugin> copy = boost::shared_ptr<BirdPlugin>(new BirdPlugin());
    copy->accessParameters() = getParameters().copy();
    return copy;
}

void BirdPlugin::updateFromImage(boost::shared_ptr<const orpheus::metamodel::MentalImage> img)
{
    _visionTest->updateFromImage(img);
    
    std::vector<boost::uuids::uuid> permitted = accessPermissions().getPermissionList();
    
    if ((permitted.size() > 0) && (img->contains(permitted[0])))
    {
        const orpheus::metamodel::MentalEntity &pobj = img->getObject(permitted[0]);
        _position = EigenToBullet(pobj.pos);
        _rotation = EigenToBullet(pobj.rot);
        _linearVelocity = EigenToBullet(pobj.lvel);
        _angularVelocity = EigenToBullet(pobj.avel);
        
        //see runaways
        _runAwayIds.clear();
        _runAwayLocations.clear();
        for (int i=1; i<img->size(); ++i)
        {
            if (img->getObject(i).sh == "SPHERE")
            {
                _runAwayIds.push_back(img->getObject(i).id);
                _runAwayLocations.push_back(EigenToBullet(img->getObject(i).pos));
            }
        }
    }
    else
    {
        //std::cerr << "Rogue Bird module !" << std::endl;
    }
}

void BirdPlugin::applyStepToImage(boost::shared_ptr<const orpheus::metamodel::MentalImage> input, boost::shared_ptr<orpheus::metamodel::MentalImage> output)
{
    std::vector<boost::uuids::uuid> permitted = accessPermissions().getPermissionList();
    
    if ((permitted.size() > 0) && (input->contains(permitted[0])) && (output->contains(permitted[0])))
    {
        const orpheus::metamodel::MentalEntity &pin = input->getObject(permitted[0]);
        orpheus::metamodel::MentalEntity &pout = output->accessObject(permitted[0]);
        pout.pos += (BulletToEigen(_position)-pin.pos);
        
        btQuaternion quat = _rotation.normalized();
        quat *= (EigenToBullet(pin.rot)).inverse();
        quat.normalize();
        quat *= (EigenToBullet(pout.rot));
        quat.normalize();
        pout.rot = BulletToEigen(quat);
        
        pout.lvel += (BulletToEigen(_linearVelocity)-pin.lvel);
        pout.avel += (BulletToEigen(_angularVelocity)-pin.avel);
    }
    else
    {
        //std::cerr << "Rogue Bird module !" << std::endl;
    }
}

void BirdPlugin::step(double dt)
{
    _angularVelocity = btVector3(0.0f, 0.0f, 0.0f);
    
    _sight(dt);
    _propulsion(dt);
    _stabilizeRoll(dt);
    //_steer(M_PI_2/4.0f, dt);
    _goTo(btVector3(0.0f, 0.0f, 0.0f), dt);
    _holdAltitude(dt);
}

void BirdPlugin::_sight(float dt)
{
    if (_useSight)
    {
        const orpheus::value_specifications::ValueBag &params = getParameters();
        float viewDistance = params.get("viewDistance")->asFloat();
        for (int i=0; i<_runAwayLocations.size(); ++i)
        {
            btVector3 from = _position+getForwardVector()*2.0f;
            btVector3 to = _runAwayLocations[i];
            
            if ((to-from).angle(getForwardVector()) > 3.0f*M_PI/4.0f) continue;
            if ((to-from).length() > viewDistance) continue;
            
            
            if (_visionTest->rayTest(from,to))
            {
                _avoid(to, M_PI_2, dt);
            }
            
        }
    }
}

void BirdPlugin::_propulsion(float dt)
{
    _linearVelocity = BIRD2_MAX_SPEED*getForwardVector();
}

void BirdPlugin::_steer(float angle, float dt)
{
    btQuaternion quat = _rotation;
    btVector3 axis = getUpVector();
    
    btQuaternion quat2(axis, angle*dt);
    
    _rotation = quat2*quat;
    _rotation.normalize();
}

void BirdPlugin::_holdAltitude(float dt)
{
    btVector3 pos = _position;
    pos = pos + (_altitude-pos.getY())*dt*btVector3(0.0f, 1.0f, 0.0f);
    _position = pos;
}

void BirdPlugin::_stabilizeRoll(float dt)
{
    btQuaternion quat = _rotation;
    btVector3 torqueVector = getUpVector().cross(btVector3(0.0f, 1.0f, 0.0f));
    float angle = getUpVector().angle(btVector3(0.0f, 1.0f, 0.0f));
    btVector3 axis = torqueVector.normalized();
    if (axis.length() != axis.length()) //in case of exactly correct position, torque vector becomes 0, therefore the normalization is NaN.
    {
        axis = btVector3(1.0f, 0.0f, 0.0f);
    }
    
    btQuaternion quat2 = btQuaternion(axis, angle*dt*10);
    
    _rotation = quat2*quat;
    _rotation.normalize();
}

void BirdPlugin::_avoid(btVector3 loc, float angle, float dt)
{
    btVector3 dir = (loc-_position).normalized();
    btVector3 deviation = (getUpVector()-dir).normalized();
    if (deviation.dot(getRightVector()) >= 0.0f)
    {
        _steer(-angle, dt);
    }
    else
    {
        _steer(angle, dt);
    }
}

void BirdPlugin::_goTo(btVector3 loc, float dt)
{
    btVector3 dir = (loc-_position).normalized();
    btVector3 deviation = (getUpVector()-dir).normalized();
    if (deviation.dot(getRightVector()) >= 0.0f)
    {
        _steer(M_PI_2/2.0f, dt);
    }
    else
    {
        _steer(-M_PI_2/2.0f, dt);
    }
}

//-------------------------------------------//

orpheus::models::Model * createObject()
{
    return new BirdPlugin();
}
