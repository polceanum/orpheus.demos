#ifndef CONVERT_H
#define CONVERT_H

#include <eigen3/Eigen/Geometry>
#include <btBulletDynamicsCommon.h>

Eigen::Vector3d BulletToEigen(btVector3);
Eigen::Quaterniond BulletToEigen(btQuaternion);
btVector3 EigenToBullet(Eigen::Vector3d);
btQuaternion EigenToBullet(Eigen::Quaterniond);

#endif
