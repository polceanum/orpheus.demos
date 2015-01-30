# This is basically the overall name of the project in Visual Studio this is the name of the Solution File


# For every executable you have with a main method you should have an add_executable line below.
# For every add executable line you should list every .cpp and .h file you have associated with that executable.  

cmake_minimum_required(VERSION 2.8)

SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O3") #add -g for debug
SET(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -O3") #add -g for debug
SET(CMAKE_CXX_LINK_EXECUTABLE "${CMAKE_CXX_LINK_EXECUTABLE} -lX11 -lXxf86vm")

# Set the following to your own paths to each library
SET(BULLET_PHYSICS_SOURCE_DIR "/home/mihai/Work/libs/bullet/trunk")
SET(ORPHEUS_DIR "/home/mihai/Work/ORPHEUS/ORPHEUS")

# You shouldn't have to modify anything below this line 
########################################################

INCLUDE_DIRECTORIES(
	./Common/include
	./Cat/include
	./Bird/include
	./Physics/include
	${BULLET_PHYSICS_SOURCE_DIR}/src
	${BULLET_PHYSICS_SOURCE_DIR}/Demos/OpenGL
	${BULLET_PHYSICS_SOURCE_DIR}/Extras/Serialize/BulletFileLoader
	${BULLET_PHYSICS_SOURCE_DIR}/Extras/Serialize/BulletWorldImporter
    ${ORPHEUS_DIR}/include
)

LINK_DIRECTORIES(
	${ORPHEUS_DIR}/../qtcreator-main-build
	${BULLET_PHYSICS_SOURCE_DIR}/src/.libs
	${BULLET_PHYSICS_SOURCE_DIR}/Demos/OpenGL
	${BULLET_PHYSICS_SOURCE_DIR}/Extras/Serialize/BulletFileLoader
	${BULLET_PHYSICS_SOURCE_DIR}/Extras/Serialize/BulletWorldImporter
)

LINK_LIBRARIES(
    #-- BULLET --#
    bulletopenglsupport
	BulletDynamics
	BulletSoftBody
	BulletCollision
	BulletWorldImporter
	BulletFileLoader
	LinearMath
	
    #-- BOOST --#
    boost_system
    boost_thread
    
    #-- ORPHEUS --#
    ORPHEUS
)

IF (WIN32)
	ADD_LIBRARY(Cat SHARED
	
		./Common/src/agent.cpp
		./Common/src/convert.cpp
        ./Cat/src/orphyCat.cpp
	)
	
	ADD_LIBRARY(Bird SHARED
	
		./Common/src/agent.cpp
		./Common/src/convert.cpp
        ./Bird/src/bird.cpp
        ./Bird/src/visionTest.cpp
	)
	
	ADD_LIBRARY(BulletPhysics SHARED
	
		./Common/src/convert.cpp
        ./Physics/src/bulletPhysics.cpp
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
	ADD_LIBRARY(Cat SHARED
	
		./Common/src/agent.cpp
		./Common/src/convert.cpp
        ./Cat/src/orphyCat.cpp
	)
	
	ADD_LIBRARY(Bird SHARED
	
		./Common/src/agent.cpp
		./Common/src/convert.cpp
        ./Bird/src/bird.cpp
        ./Bird/src/visionTest.cpp
	)
	
	ADD_LIBRARY(BulletPhysics SHARED
	
		./Common/src/convert.cpp
        ./Physics/src/bulletPhysics.cpp
	)
ENDIF()

