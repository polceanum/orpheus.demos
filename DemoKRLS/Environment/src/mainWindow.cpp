#include "Communication/communicationManager.h"

#include "bulletPerceptionVE_testKRLS.h"

int main(int argc,char** argv)
{
	std::string id = "me";
	orpheus::communication::CommunicationManager::getInstance(id); //start server
	
    BulletPerceptionVE ccdDemo(0.1f); //perception delay
    ccdDemo.initialize();
    ccdDemo.createScene();
    
    return glutmain(argc, argv,1024,600,"ORPHEUS :: Orphy the cat 2.0",&ccdDemo);
}

