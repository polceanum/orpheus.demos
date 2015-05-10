#!/bin/sh

######################################################################################

#Create libs folder
mkdir ./libs

######################################################################################

#Set up ORPHEUS
cd ./libs
echo "--------------------------"
echo "Creating ORPHEUS folder..."
echo "--------------------------"
mkdir ./ORPHEUS
cd ./ORPHEUS
echo "---------------------------------"
echo "Downloading ORPHEUS repository..."
echo "---------------------------------"
git clone https://polceanum@bitbucket.org/polceanum/orpheus.git .
git fetch && git checkout v0.1
cd ../..

######################################################################################

#Set up Bullet
cd ./libs
echo "--------------------------------"
echo "Creating BulletPhysics folder..."
echo "--------------------------------"
mkdir ./BulletPhysics
cd ./BulletPhysics
echo "----------------------------"
echo "Checking if I have Bullet..."
echo "----------------------------"
if [ ! -f ./BulletPhysics_fPIC_version.zip ]; then
	echo "--------------------------------------------------------------"
    echo "I don't have it. Downloading custom version of Bullet Physics."
    echo "--------------------------------------------------------------"
    wget https://www.dropbox.com/s/6fs65lhsgir7ozp/BulletPhysics_fPIC_version.zip
    echo "--------------------------------------------"
    echo "Extracting downloaded Bullet Physics archive"
    echo "--------------------------------------------"
    unzip -qq ./BulletPhysics_fPIC_version.zip
else
    echo "----------------"
    echo "Already have it."
    echo "----------------"
fi
cd ../..

######################################################################################

#Set up Irrlicht
#cd ./libs
#echo "--------------------------"
#echo "Creating Irrlicht folder..."
#echo "--------------------------"
#mkdir ./irrlicht-1.8
#cd ./irrlicht-1.8
#echo "---------------------------------"
#echo "Downloading Irrlicht repository..."
#echo "---------------------------------"
#svn checkout svn://svn.code.sf.net/p/irrlicht/code/tags/release-1.8/ .
#cd ../..

######################################################################################

#Set up dlib
cd ./libs
echo "--------------------------"
echo "Creating dlib folder..."
echo "--------------------------"
mkdir ./dlib
cd ./dlib
echo "--------------------------"
echo "Checking if I have dlib..."
echo "--------------------------"
if [ ! -f ./dlib-18.15.tar.bz2 ]; then
	echo "---------------------------------------------------"
    echo "I don't have it. Downloading dlib from SourceForge."
    echo "---------------------------------------------------"
    wget http://kent.dl.sourceforge.net/project/dclib/dlib/v18.15/dlib-18.15.tar.bz2
    echo "----------------------------------"
    echo "Extracting downloaded dlib archive"
    echo "----------------------------------"
    tar jxf ./dlib-18.15.tar.bz2
else
    echo "----------------"
    echo "Already have it."
    echo "----------------"
fi
cd ../..

######################################################################################

######################################################################################
#Start building
######################################################################################

#Build ORPHEUS
echo "--------------------"
echo "Compiling ORPHEUS..."
echo "--------------------"
cd ./libs/ORPHEUS
mkdir build
cd build
cmake ..
make -j3
cd ../../..

######################################################################################

#Build Bullet
echo "-------------------"
echo "Compiling Bullet..."
echo "-------------------"
cd ./libs/BulletPhysics/trunk
./autogen.sh
./configure
make -j3
cd ../../..

######################################################################################

#Build Bullet
echo "-----------------"
echo "Compiling dlib..."
echo "-----------------"
cd ./libs/dlib/dlib-18.15
cmake ./dlib
make -j3
cd ../../../..

######################################################################################

echo "Configuration complete."
