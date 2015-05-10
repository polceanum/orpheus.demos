#!/bin/sh

######################################################################################

mkdir ./bin
cd ./bin

#########################################
echo "------------------------"
echo "Building OrphyTheCat ..."
echo "------------------------"

#Build OrphyTheCat
mkdir OrphyTheCat
cd OrphyTheCat
mkdir Environment
cd Environment
CWD=$(pwd)
cmake -DORPHEUS_INCLUDE=${CWD}/../../../libs/ORPHEUS/include -DORPHEUS_LIBS=${CWD}/../../../libs/ORPHEUS/build -DBULLET_PHYSICS_SOURCE_DIR=${CWD}/../../../libs/BulletPhysics/trunk ../../../OrphyTheCat/Environment/
make
cd ..
mkdir Models
cd Models
CWD=$(pwd)
cmake -DORPHEUS_INCLUDE=${CWD}/../../../libs/ORPHEUS/include -DORPHEUS_LIBS=${CWD}/../../../libs/ORPHEUS/build -DBULLET_PHYSICS_SOURCE_DIR=${CWD}/../../../libs/BulletPhysics/trunk ../../../OrphyTheCat/Models/
make
cd ..

#make links
ln -s ./Environment/orphyTheCat .
ln -s ./Models/libCat.so .
ln -s ./Models/libBird.so .
ln -s ./Models/libBulletPhysics.so .
cd ..

echo "-------------------"
echo "Built OrphyTheCat !"
echo "-------------------"
#########################################

#########################################
echo "---------------------"
echo "Building DemoKRLS ..."
echo "---------------------"

#Build OrphyTheCat
mkdir DemoKRLS
cd DemoKRLS
mkdir Environment
cd Environment
CWD=$(pwd)
cmake -DORPHEUS_INCLUDE=${CWD}/../../../libs/ORPHEUS/include -DORPHEUS_LIBS=${CWD}/../../../libs/ORPHEUS/build -DBULLET_PHYSICS_SOURCE_DIR=${CWD}/../../../libs/BulletPhysics/trunk ../../../DemoKRLS/Environment/
make
cd ..
mkdir Models
cd Models
CWD=$(pwd)
cmake -DORPHEUS_INCLUDE=${CWD}/../../../libs/ORPHEUS/include -DORPHEUS_LIBS=${CWD}/../../../libs/ORPHEUS/build -DBULLET_PHYSICS_SOURCE_DIR=${CWD}/../../../libs/BulletPhysics/trunk -DDLIB_INCLUDE=${CWD}/../../../libs/dlib/dlib-18.15 -DDLIB_LIBS=${CWD}/../../../libs/dlib/dlib-18.15 ../../../DemoKRLS/Models/
make
cd ..

#make links
ln -s ./Environment/demoKRLS .
ln -s ./Models/libKRLS.so .
ln -s ./Models/libBulletPhysics.so .
cd ..

echo "----------------"
echo "Built DemoKRLS !"
echo "----------------"
#########################################

cd ..
######################################################################################

echo "Build complete."
