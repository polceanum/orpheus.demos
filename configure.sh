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
make
cd ../../..

######################################################################################

#Build Bullet
echo "-------------------"
echo "Compiling Bullet..."
echo "-------------------"
cd ./libs/BulletPhysics/trunk
./autogen.sh
./configure
make
cd ../../..

######################################################################################

#Build Bullet
echo "-------------------"
echo "Compiling Bullet..."
echo "-------------------"
cd ./libs/BulletPhysics/trunk
./autogen.sh
./configure
make
cd ../../..

######################################################################################

echo "Configuration complete."
