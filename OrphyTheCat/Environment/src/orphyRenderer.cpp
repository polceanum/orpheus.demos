#include "orphyRenderer.h"

#include "bulletPerceptionVE_orphy2.h"

#include <irrlicht.h>

/*
In the Irrlicht Engine, everything can be found in the namespace 'irr'. So if
you want to use a class of the engine, you have to write irr:: before the name
of the class. For example to use the IrrlichtDevice write: irr::IrrlichtDevice.
To get rid of the irr:: in front of the name of every class, we tell the
compiler that we use that namespace from now on, and we will not have to write
irr:: anymore.
*/
using namespace irr;

/*
There are 5 sub namespaces in the Irrlicht Engine. Take a look at them, you can
read a detailed description of them in the documentation by clicking on the top
menu item 'Namespace List' or by using this link:
http://irrlicht.sourceforge.net/docu/namespaces.html
Like the irr namespace, we do not want these 5 sub namespaces now, to keep this
example simple. Hence, we tell the compiler again that we do not want always to
write their names.
*/
using namespace core;
using namespace scene;
using namespace video;
using namespace io;
using namespace gui;

/*
To be able to use the Irrlicht.DLL file, we need to link with the Irrlicht.lib.
We could set this option in the project settings, but to make it easy, we use a
pragma comment lib for VisualStudio. On Windows platforms, we have to get rid
of the console window, which pops up when starting a program with main(). This
is done by the second pragma. We could also use the WinMain method, though
losing platform independence then.
*/
#ifdef _IRR_WINDOWS_
#pragma comment(lib, "Irrlicht.lib")
#pragma comment(linker, "/subsystem:windows /ENTRY:mainCRTStartup")
#endif

OrphyRenderer::OrphyRenderer()
{
    
}

OrphyRenderer::~OrphyRenderer()
{
    
}

/*
This is the main method. We can now use main() on every platform.
*/
int OrphyRenderer::run()
{
	/*
	The most important function of the engine is the createDevice()
	function. The IrrlichtDevice is created by it, which is the root
	object for doing anything with the engine. createDevice() has 7
	parameters:

	- deviceType: Type of the device. This can currently be the Null-device,
	   one of the two software renderers, D3D8, D3D9, or OpenGL. In this
	   example we use EDT_SOFTWARE, but to try out, you might want to
	   change it to EDT_BURNINGSVIDEO, EDT_NULL, EDT_DIRECT3D8,
	   EDT_DIRECT3D9, or EDT_OPENGL.

	- windowSize: Size of the Window or screen in FullScreenMode to be
	   created. In this example we use 640x480.

	- bits: Amount of color bits per pixel. This should be 16 or 32. The
	   parameter is often ignored when running in windowed mode.

	- fullscreen: Specifies if we want the device to run in fullscreen mode
	   or not.

	- stencilbuffer: Specifies if we want to use the stencil buffer (for
	   drawing shadows).

	- vsync: Specifies if we want to have vsync enabled, this is only useful
	   in fullscreen mode.

	- eventReceiver: An object to receive events. We do not want to use this
	   parameter here, and set it to 0.

	Always check the return value to cope with unsupported drivers,
	dimensions, etc.
	*/
	IrrlichtDevice *device = createDevice( video::EDT_OPENGL, dimension2d<u32>(1280, 1024), 32, false, true, false, 0);

	if (!device)
		return 1;

	/*
	Set the caption of the window to some nice text. Note that there is an
	'L' in front of the string. The Irrlicht Engine uses wide character
	strings when displaying text.
	*/
	device->setWindowCaption(L"Orphy the cat");

	/*
	Get a pointer to the VideoDriver, the SceneManager and the graphical
	user interface environment, so that we do not always have to write
	device->getVideoDriver(), device->getSceneManager(), or
	device->getGUIEnvironment().
	*/
	IVideoDriver* driver = device->getVideoDriver();
	ISceneManager* smgr = device->getSceneManager();
	IGUIEnvironment* guienv = device->getGUIEnvironment();
    
	/*
	To look at the mesh, we place a camera into 3d space at the position
	(0, 30, -40). The camera looks from there to (0,5,0), which is
	approximately the place where our md2 model is.
	*/
	ICameraSceneNode* camera = smgr->addCameraSceneNodeFPS(0, 100.0f, 0.05f);
    camera->setFarValue(10000.0f); // this increase a shadow visible range.
    device->getCursorControl()->setVisible(false);
    
    {
        ISceneNode* node = smgr->addLightSceneNode(0, core::vector3df(50,1000,1000), video::SColorf(1.0f, 0.6f, 0.7f, 1.0f), 800.0f);
        smgr->setAmbientLight(video::SColorf(0.3f, 0.3f, 0.3f, 1.0f)); 
    }
    
    {
        driver->setTextureCreationFlag(video::ETCF_CREATE_MIP_MAPS, false);
        
        scene::ISceneNode* skydome=smgr->addSkyDomeSceneNode(driver->getTexture("media/skydome.jpg"),16,8,0.95f,2.0f);
    
        driver->setTextureCreationFlag(video::ETCF_CREATE_MIP_MAPS, true);
    }

	/*
	Ok, now we have set up the scene, lets draw everything: We run the
	device in a while() loop, until the device does not want to run any
	more. This would be when the user closes the window or presses ALT+F4
	(or whatever keycode closes a window).
	*/
    
    BulletPerceptionVE ccdDemo(0.5f); //perception delay
    ccdDemo.initialize();
    ccdDemo.createScene();
    
    int nrOfBirds = ccdDemo.getNrOfBirds();
    int nrOfObstacles = ccdDemo.getNrOfObstacles();
    
    std::vector<IMeshSceneNode*> objects;
    
    //------------------------------------------------------------------------------------//
    {
        //ground
        IMeshSceneNode* node = smgr->addCubeSceneNode(1.0f);
        node->setScale(vector3df(500, 50, 500));
        node->setPosition(vector3df(0.0, -24.0f, 0.0f));
        
        if (node)
        {
            node->setMaterialFlag(EMF_LIGHTING, false);
            node->setMaterialFlag(EMF_ANTI_ALIASING, true);
            node->setMaterialTexture( 0, driver->getTexture("media/Green_Grass_Texture_01_by_goodtextures.jpg") );
            node->getMaterial(0).getTextureMatrix(0).setTextureScale(100, 100);
        }
        
        node->setAutomaticCulling(EAC_OFF);
        
        objects.push_back(node);
    }
    //------------------------------------------------------------------------------------//
    {
        //cat
        IMesh* mesh = smgr->getMesh("media/cat/cat.obj");
        if (!mesh)
        {
            device->drop();
            return 1;
        }
        
        IMeshSceneNode* node = smgr->addMeshSceneNode( mesh );
        
        if (node)
        {
            node->setScale(vector3df(2, 2, 2));
            
            node->setMaterialFlag(EMF_LIGHTING, false);
            node->setMaterialTexture( 0, driver->getTexture("media/cat/cat_diff.tga") );
            node->setMaterialTexture( 1, driver->getTexture("media/cat/cat_spec.tga") );
            node->setMaterialTexture( 2, driver->getTexture("media/cat/cat_norm.tga") );
            
            
            IShadowVolumeSceneNode* shadow = node->addShadowVolumeSceneNode();
            shadow->setMaterialFlag(EMF_ANTI_ALIASING, true);
            shadow->setMaterialFlag(EMF_USE_MIP_MAPS, true );
            shadow->setMaterialFlag(EMF_ANISOTROPIC_FILTER, true );
            smgr->setShadowColor(video::SColor(150,0,0,0));
            
        }
        
        objects.push_back(node);
    }
    //------------------------------------------------------------------------------------//
    for (int i=0; i<nrOfBirds; ++i)
    {
        IMesh* mesh = smgr->getMesh("media/humbird/HUMBIRD.3DS");
        if (!mesh)
        {
            device->drop();
            return 1;
        }
        
        IMeshSceneNode* node = smgr->addMeshSceneNode( mesh );
        
        if (node)
        {
            node->setScale(vector3df(20, 20, 20));
            //node->setRotation(vector3df(0.0f, 180.0f, 0.0f));
            
            node->setMaterialFlag(EMF_LIGHTING, false);
            node->setMaterialTexture( 0, driver->getTexture("media/humbird/humbird.jpg") );
            
            /*
            IShadowVolumeSceneNode* shadow = node->addShadowVolumeSceneNode();
            shadow->setMaterialFlag(EMF_ANTI_ALIASING, true);
            shadow->setMaterialFlag(EMF_USE_MIP_MAPS, true );
            shadow->setMaterialFlag(EMF_ANISOTROPIC_FILTER, true );
            smgr->setShadowColor(video::SColor(150,0,0,0));
            */
        }
        
        objects.push_back(node);
    }
    //------------------------------------------------------------------------------------//
    for (int i=0; i<nrOfObstacles; ++i)
    {
        IMeshSceneNode* node = smgr->addCubeSceneNode(1.0f);
        node->setScale(vector3df(5, 20, 5));
        
        if (node)
        {
            node->setMaterialFlag(EMF_LIGHTING, false);
            node->setMaterialFlag(EMF_ANTI_ALIASING, true);
            node->setMaterialTexture( 0, driver->getTexture("media/wall.bmp") );
            node->getMaterial(0).getTextureMatrix(0).setTextureScale(3, 10);
            
            IShadowVolumeSceneNode* shadow = node->addShadowVolumeSceneNode();
            shadow->setMaterialFlag(EMF_ANTI_ALIASING, true);
            shadow->setMaterialFlag(EMF_USE_MIP_MAPS, true );
            shadow->setMaterialFlag(EMF_ANISOTROPIC_FILTER, true );
            smgr->setShadowColor(video::SColor(150,0,0,0));
        }
        
        node->setAutomaticCulling(EAC_OFF);
        
        objects.push_back(node);
    }
    //------------------------------------------------------------------------------------//
    
    
	while(device->run())
	{
        ccdDemo.step(0.0f, false);
        
        for (int i=1; i<objects.size(); ++i)
        {
            btCollisionObject* obj = ccdDemo.getDynamicsWorld()->getCollisionObjectArray()[i];
			btRigidBody* body = btRigidBody::upcast(obj);
            
            btTransform loc;
            loc.setIdentity();
            body->getMotionState()->getWorldTransform(loc);
            btVector3 pos = loc.getOrigin();
            btQuaternion rot = loc.getRotation();
            
            IMeshSceneNode* node = objects[i];
            
            quaternion q = quaternion(rot.x(), rot.y(), rot.z(), rot.w());
            q.normalize();
            vector3df vrot;
            q.toEuler(vrot);
            vrot = vrot * 180.0f/3.1415f;
            if (i >= 2 && i<2+nrOfBirds)
            {
                vrot.Y += 180.0f;
            }
            
            node->setRotation(vrot);
            node->setPosition(vector3df(pos.x(), pos.y(), pos.z()));
        }

        driver->beginScene(true, true, SColor(255,240,240,240));
        
		smgr->drawAll();
		guienv->drawAll();
        
        driver->drawStencilShadow();

		driver->endScene();
	}

	/*
	After we are done with the render loop, we have to delete the Irrlicht
	Device created before with createDevice(). In the Irrlicht Engine, you
	have to delete all objects you created with a method or function which
	starts with 'create'. The object is simply deleted by calling ->drop().
	See the documentation at irr::IReferenceCounted::drop() for more
	information.
	*/
	device->drop();

	return 0;
}

/*
That's it. Compile and run.
**/
