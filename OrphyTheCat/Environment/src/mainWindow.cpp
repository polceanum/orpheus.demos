#include "Communication/communicationManager.h"

//#include "orphyRenderer.h"
#include "bulletPerceptionVE_orphy2.h"

int main(int argc,char** argv)
{
	std::string id = "me";
	orpheus::communication::CommunicationManager::getInstance(id); //start server
	
    //bool prettyGraphics = false; //choose between pretty graphics and raw view -- raw view provides extra information such as bird sight
    
    //if (prettyGraphics)
    //{
    //    OrphyRenderer ccdDemo;
    //    return ccdDemo.run();
    //}
    //else
    {
        BulletPerceptionVE ccdDemo(0.5f); //perception delay
        ccdDemo.initialize();
        ccdDemo.createScene();
        
        return glutmain(argc, argv,1024,600,"ORPHEUS :: Orphy the cat 2.0",&ccdDemo);
    }
}

