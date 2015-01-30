#include "visionTest.h"
#include "convert.h"

#include <btBulletDynamicsCommon.h>


//----------------------------------------------------------------------------------------------------------------------------------------//
//public:

VisionTest::VisionTest()
{
    
}

VisionTest::~VisionTest()
{
	
}

void VisionTest::updateFromImage(boost::shared_ptr<const orpheus::metamodel::MentalImage> img)
{
    _img = img->copy();
}

bool VisionTest::rayTest(btVector3 &from, btVector3 &to)
{
    for (size_t i=1; i<_img->size(); ++i)
    {
        const orpheus::metamodel::MentalEntity &obj = _img->getObject(i);
        
        if (obj.sh == "BOX")
        {
            Eigen::Vector3d trFrom = obj.rot.inverse() * (Eigen::Vector3d(from.x(), from.y(), from.z())-obj.pos);
            Eigen::Vector3d trTo = obj.rot.inverse() * (Eigen::Vector3d(to.x(), to.y(), to.z())-obj.pos);
            
            //very rudimentary raytrace
            Eigen::Vector3d dir = (trTo-trFrom).normalized();
            double step = 0.01;
            double dist = (trTo-trFrom).norm();
            
            for (double r=0.0; r<dist; r+=step)
            {
                Eigen::Vector3d pos = trFrom + dir*r;
                
                if ((pos.x() >= -obj.shSize.x() && pos.x() <= obj.shSize.x()) &&
                    (pos.y() >= -obj.shSize.y() && pos.y() <= obj.shSize.y()) &&
                    (pos.z() >= -obj.shSize.z() && pos.z() <= obj.shSize.z()))
                {
                    return false; //collides with box
                }
            }
        }
        else if (obj.sh == "CYLINDERY")
        {
            Eigen::Vector3d trFrom = obj.rot.inverse() * (Eigen::Vector3d(from.x(), from.y(), from.z())-obj.pos);
            Eigen::Vector3d trTo = obj.rot.inverse() * (Eigen::Vector3d(to.x(), to.y(), to.z())-obj.pos);
            
            //very rudimentary raytrace
            Eigen::Vector3d dir = (trTo-trFrom).normalized();
            double step = 0.01;
            double dist = (trTo-trFrom).norm();
            
            for (double r=0.0; r<dist; r+=step)
            {
                Eigen::Vector3d pos = trFrom + dir*r;
                
                if (((pos.x()/obj.shSize.x())*(pos.x()/obj.shSize.x()) + (pos.z()/obj.shSize.z())*(pos.z()/obj.shSize.z()) <= 1.0) &&
                    (pos.y() >= -obj.shSize.y() && pos.y() <= obj.shSize.y()))
                {
                    return false; //collides with cylinder
                }
            }
        }
    }
    
    return true;
}
