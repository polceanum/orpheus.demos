#!/bin/sh

######################################################################################

mkdir ./bin
cd ./bin

#########################################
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
#########################################

cd ..
######################################################################################

echo "Build complete."
