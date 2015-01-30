# This is basically the overall name of the project in Visual Studio this is the name of the Solution File


# For every executable you have with a main method you should have an add_executable line below.
# For every add executable line you should list every .cpp and .h file you have associated with that executable.  

cmake_minimum_required(VERSION 2.8)

SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O3") #add -g for debug
SET(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -O3") #add -g for debug
SET(CMAKE_CXX_LINK_EXECUTABLE "${CMAKE_CXX_LINK_EXECUTABLE} -lX11 -lXxf86vm")

# Set the following to your own paths to each library
SET(BULLET_PHYSICS_SOURCE_DIR "/home/mihai/Work/libs/bullet/trunk")
SET(IRRLICHT_DIR "/home/mihai/Work/libs/irrlicht-1.8")
SET(ORPHEUS_DIR "/home/mihai/Work/ORPHEUS/ORPHEUS")

# This is the variable for Windows.  I use this to define the root of my directory structure.
SET(GLUT_ROOT ${BULLET_PHYSICS_SOURCE_DIR}/Glut)

# You shouldn't have to modify anything below this line 
########################################################

INCLUDE_DIRECTORIES(
	./include
	${BULLET_PHYSICS_SOURCE_DIR}/src
	${BULLET_PHYSICS_SOURCE_DIR}/Demos/OpenGL
	${BULLET_PHYSICS_SOURCE_DIR}/Extras/Serialize/BulletFileLoader
	${BULLET_PHYSICS_SOURCE_DIR}/Extras/Serialize/BulletWorldImporter
    ${IRRLICHT_DIR}/include
    ${ORPHEUS_DIR}/include
)

LINK_DIRECTORIES(
	${BULLET_PHYSICS_SOURCE_DIR}/src/.libs
	${BULLET_PHYSICS_SOURCE_DIR}/Demos/OpenGL
	${BULLET_PHYSICS_SOURCE_DIR}/Extras/Serialize/BulletFileLoader
	${BULLET_PHYSICS_SOURCE_DIR}/Extras/Serialize/BulletWorldImporter
    ${IRRLICHT_DIR}/lib/Linux
    ${ORPHEUS_DIR}/../qtcreator-main-build
)

LINK_LIBRARIES(
    #-- ORPHEUS --#
    ORPHEUS
    
    #-- BULLET --#
    bulletopenglsupport
	BulletDynamics
	BulletSoftBody
	BulletCollision
	BulletWorldImporter
	BulletFileLoader
	LinearMath

    #-- OpenGL --#
	glut
	GL
	GLU

    #-- BOOST --#
	boost_system
	boost_thread
    
    #-- IRRLICHT --#
    Irrlicht
)

IF (WIN32)
	ADD_EXECUTABLE(orphyTheCat
        ################# test environments #################
        ./src/agent.cpp
        ./src/orphyCat.cpp
        ./src/bird.cpp
        ./src/catController.cpp
        ./src/catchGoal.cpp
        
        ./src/orphyRenderer.cpp
        ./src/bulletPerceptionVE_orphy2.cpp
        #####################################################
        
        ./src/mainWindow.cpp
        
        ${BULLET_PHYSICS_SOURCE_DIR}/build/bullet.rc
	)
	
	IF (WIN32)
		IF (NOT INTERNAL_CREATE_DISTRIBUTABLE_MSVC_PROJECTFILES)
			IF (CMAKE_CL_64)
				ADD_CUSTOM_COMMAND(
					TARGET AppForkLiftDemo
					POST_BUILD
					COMMAND ${CMAKE_COMMAND} ARGS -E copy_if_different ${BULLET_PHYSICS_SOURCE_DIR}/glut64.dll ${CMAKE_CURRENT_BINARY_DIR}
				)
			ELSE(CMAKE_CL_64)
				ADD_CUSTOM_COMMAND(
					TARGET AppForkLiftDemo
					POST_BUILD
					COMMAND ${CMAKE_COMMAND} ARGS -E copy_if_different ${BULLET_PHYSICS_SOURCE_DIR}/GLUT32.DLL ${CMAKE_CURRENT_BINARY_DIR}
				)
			ENDIF(CMAKE_CL_64)
		ENDIF (NOT INTERNAL_CREATE_DISTRIBUTABLE_MSVC_PROJECTFILES)
	ENDIF(WIN32)
	
ELSE()
	ADD_EXECUTABLE(orphyTheCat
        ################# test environments #################
        ./src/agent.cpp
        ./src/orphyCat.cpp
        ./src/bird.cpp
        ./src/catController.cpp
        ./src/catchGoal.cpp
        
        ./src/orphyRenderer.cpp
        ./src/bulletPerceptionVE_orphy2.cpp
        #####################################################
        
        ./src/mainWindow.cpp
	)
ENDIF()
