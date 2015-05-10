# This is basically the overall name of the project in Visual Studio this is the name of the Solution File


# For every executable you have with a main method you should have an add_executable line below.
# For every add executable line you should list every .cpp and .h file you have associated with that executable.  

cmake_minimum_required(VERSION 2.8)

SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O3") #add -g for debug
SET(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -O3") #add -g for debug
SET(CMAKE_CXX_LINK_EXECUTABLE "${CMAKE_CXX_LINK_EXECUTABLE} -lX11 -lXxf86vm")

# You shouldn't have to modify anything below this line 
########################################################

INCLUDE_DIRECTORIES(
	./KRLS/include
	./Common/include
	./Physics/include
	${BULLET_PHYSICS_SOURCE_DIR}/src
	${BULLET_PHYSICS_SOURCE_DIR}/Demos/OpenGL
    ${ORPHEUS_INCLUDE}
    ${DLIB_INCLUDE}
)

LINK_DIRECTORIES(
	${ORPHEUS_LIBS}
	${BULLET_PHYSICS_SOURCE_DIR}/src/.libs
	${BULLET_PHYSICS_SOURCE_DIR}/Demos/OpenGL
	${DLIB_LIBS}
)

LINK_LIBRARIES(
    #-- BULLET --#
    bulletopenglsupport
	BulletDynamics
	BulletSoftBody
	BulletCollision
	LinearMath
	
    #-- BOOST --#
    boost_system
    boost_thread
    
    #-- ORPHEUS --#
    ORPHEUS
    
    #-- dlib --#
    dlib
)

IF (WIN32)
	ADD_LIBRARY(KRLS SHARED
	
		./KRLS/src/krls.cpp
	)
	
	ADD_LIBRARY(BulletPhysics SHARED
	
		./Common/src/convert.cpp
        ./Physics/src/bulletPhysics.cpp
	)
	
ELSE()
	ADD_LIBRARY(KRLS SHARED
	
		./KRLS/src/krls.cpp
	)
	
	ADD_LIBRARY(BulletPhysics SHARED
	
		./Common/src/convert.cpp
        ./Physics/src/bulletPhysics.cpp
	)
ENDIF()

