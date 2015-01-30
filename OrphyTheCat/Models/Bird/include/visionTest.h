#ifndef AGENT_VISION_TEST_H
#define AGENT_VISION_TEST_H

#include <string>

#include <boost/shared_ptr.hpp>

#include <btBulletDynamicsCommon.h>

#include <Metamodel/mentalImage.h>

//-----------------------------------------------------------------//

class VisionTest
{
public:
	VisionTest();
	virtual ~VisionTest();
	
    virtual void updateFromImage(boost::shared_ptr<const orpheus::metamodel::MentalImage> img);
    
    bool rayTest(btVector3&, btVector3&);
    
private:
    boost::shared_ptr<const orpheus::metamodel::MentalImage> _img;
};

#endif

