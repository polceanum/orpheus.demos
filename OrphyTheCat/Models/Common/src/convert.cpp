#include "convert.h"

Eigen::Vector3d BulletToEigen(btVector3 v)
{
    return Eigen::Vector3d(v.x(), v.y(), v.z());
}

Eigen::Quaterniond BulletToEigen(btQuaternion q)
{
    return Eigen::Quaterniond(q.w(), q.x(), q.y(), q.z());
}

btVector3 EigenToBullet(Eigen::Vector3d v)
{
    return btVector3(v.x(), v.y(), v.z());
}

btQuaternion EigenToBullet(Eigen::Quaterniond q)
{
    return btQuaternion(q.x(), q.y(), q.z(), q.w());
}
