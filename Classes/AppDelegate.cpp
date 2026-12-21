//cd C:\Users\polyp\Desktop\CP\cs\proj.android
//gradlew.bat :cs:assembleDebug 2>&1 | findstr /i "error: error failed failure fatal exception"


#include "Content.h"
#include "AppDelegate.h"
#include "CoreClass.h"
#include "Func_Net.h"
#include "Func_MergeRoulette.h"
#include "GameNotifications.h"
#include <cstdlib>
//#define SDKBOX_ENABLED
#ifdef SDKBOX_ENABLED
#include "PluginAdMob/PluginAdMob.h"
#endif

 #define USE_AUDIO_ENGINE 1
 //#define USE_SIMPLE_AUDIO_ENGINE 1

#if USE_AUDIO_ENGINE && USE_SIMPLE_AUDIO_ENGINE
#error "Don't use AudioEngine and SimpleAudioEngine at the same time. Please just select one in your game!"
#endif

#ifdef USE_AUDIO_ENGINE
#include "audio/include/AudioEngine.h"
using namespace cocos2d::experimental;
#else //USE_SIMPLE_AUDIO_ENGINE
#include "audio/include/SimpleAudioEngine.h"
using namespace CocosDenshion;
#endif

#if CC_TARGET_PLATFORM == CC_PLATFORM_WIN32 && defined(GAMEDEBUG)
namespace {
WNDPROC exactFramePreviousProc=nullptr;
LRESULT CALLBACK ExactFrameWindowProc(HWND window,UINT message,WPARAM w,LPARAM l){
 const LRESULT result=CallWindowProc(exactFramePreviousProc,window,message,w,l);
 if(message==WM_GETMINMAXINFO){auto* limits=reinterpret_cast<MINMAXINFO*>(l);limits->ptMaxTrackSize.x=8192;limits->ptMaxTrackSize.y=8192;}
 return result;
}
void EnableExactQaFrame(cocos2d::GLViewImpl* view){
 const char* path=getenv("CS_QA_ACCOUNT_PATH");
 if(!getenv("CS_QA_EXACT_FRAME")||!getenv("CS_DEBUG_LOCAL_SAVE")||!path||std::string(path).find("/output/device-pixel-review-20261221/")==std::string::npos)return;
 const HWND window=view->getWin32Window();
 exactFramePreviousProc=reinterpret_cast<WNDPROC>(SetWindowLongPtr(window,GWLP_WNDPROC,reinterpret_cast<LONG_PTR>(ExactFrameWindowProc)));
}
}
#endif
USING_NS_CC;
static cocos2d::Size designResolutionSize = cocos2d::Size(640, 640 * 133 / 100);
//static cocos2d::Size designResolutionSize = cocos2d::Size(640, 640 * 208 / 100);
//static cocos2d::Size designResolutionSize = cocos2d::Size(1080, 2340);
//static cocos2d::Size designResolutionSize = cocos2d::Size(1024, 2048);
static cocos2d::Size smallResolutionSize = cocos2d::Size(320, 480);
static cocos2d::Size mediumResolutionSize = cocos2d::Size(768, 1024);
static cocos2d::Size largeResolutionSize = cocos2d::Size(1536, 2048);

AppDelegate::AppDelegate()
{
}

AppDelegate::~AppDelegate()
{
	//콘텐츠를 받던 실이 있으면 멈추기를 기다린다. 안 기다리면 실이 살아 있는
	//채로 프로세스가 끝나 파일이 반쪽으로 남을 수 있다.
	ContentShutdown();

#if USE_AUDIO_ENGINE
	AudioEngine::end();
#elif USE_SIMPLE_AUDIO_ENGINE
	SimpleAudioEngine::end();
#endif
}

// if you want a different context, modify the value of glContextAttrs
// it will affect all platforms
void AppDelegate::initGLContextAttrs()
{
	// set OpenGL context attributes: red,green,blue,alpha,depth,stencil,multisamplesCount
	GLContextAttrs glContextAttrs = {8, 8, 8, 8, 24, 8, 0};
	//GLContextAttrs glContextAttrs = { 0, 0, 0, 0, 0, 8, 0 };
	//GLContextAttrs glContextAttrs = { 4, 4, 4, 4, 16, 0, 0 };

	GLView::setGLContextAttrs(glContextAttrs);
}

// if you want to use the package manager to install more packages,  
// don't modify or remove this function
static int register_all_packages()
{
	return 0; //flag for packages manager
}

bool AppDelegate::applicationDidFinishLaunching() {
	// UserDefault caches its path at first access, before title NetInit runs.
	NetPrepareWritableDirectory();
	//뒤에서 다 받아둔 콘텐츠가 있으면 지금 넣고, 그 폴더를 검색 경로 맨 앞에
	//놓는다. 리소스를 하나라도 읽기 전에 해야 한다. 나중에 하면 이미 읽어둔
	//것이 앱에 딸려온 옛 파일로 굳는다.
	//네트워크를 안 탄다. 파일 이름만 바꾸므로 순식간이다.
	ContentBoot();

	//손으로 덮어쓰기(개발용). ContentBoot 이 쓰기 가능 경로를 잡은 뒤라야
	//폴더 자리를 알 수 있어서 바로 뒤에 둔다.
	//
	//내려받은 콘텐츠보다 앞에 끼워야 하므로 ContentBoot 뒤가 맞다. 앞에서
	//넣으면 ContentBoot 이 자기 폴더를 다시 맨 앞에 꽂아 뒤로 밀려난다.
	ContentOverrideBoot();
	// External artwork is available only to the isolated native review process.
	if (std::getenv("CS_MERGE_REVIEW") && std::getenv("CS_PORTRAIT_REVIEW")) {
		if (const char* sample = std::getenv("CS_PORTRAIT_SAMPLE_ASSETS"))
			FileUtils::getInstance()->addSearchPath(sample, true);
	}

#ifdef SDKBOX_ENABLED
	sdkbox::PluginAdMob::init();
#endif
	// initialize director
	auto director = Director::getInstance();
	auto glview = director->getOpenGLView();
	if(!glview) {
#if (CC_TARGET_PLATFORM == CC_PLATFORM_WIN32) || (CC_TARGET_PLATFORM == CC_PLATFORM_MAC) || (CC_TARGET_PLATFORM == CC_PLATFORM_LINUX)
		#if defined(CS_STEAM_PC)
        glview = GLViewImpl::createWithRect("Castle Survivor - PC Preview", cocos2d::Rect(0,0,1280,720),1.0f,true);
#else
        glview = GLViewImpl::createWithRect("Castle Survivor", cocos2d::Rect(0, 0, designResolutionSize.width, designResolutionSize.height));
#if CC_TARGET_PLATFORM == CC_PLATFORM_WIN32 && defined(GAMEDEBUG)
        EnableExactQaFrame(static_cast<GLViewImpl*>(glview));
#endif
		// Set the design resolution
		glview->setFrameSize(640, 640 * 134 / 100);//WINDOWS
		if(const char* height=getenv("CS_WINDOW_HEIGHT"))glview->setFrameSize(640,Max(850,Min(1600,atoi(height))));
		if(getenv("CS_MERGE_REVIEW")) {
			const char* height=getenv("CS_MERGE_REVIEW_HEIGHT");
			glview->setFrameSize(640,height?Max(850,Min(1600,atoi(height))):850);
		}
		if(getenv("CS_CASTLE_REVIEW_PATH")&&getenv("CS_BATTLE_MENU_REVIEW")) {
			const char* reviewHeight=getenv("CS_BATTLE_MENU_HEIGHT");
			const int height=reviewHeight?atoi(reviewHeight):725;
			glview->setFrameSize(640,Max(640,Min(1600,height)));
		}
		if(const char* wide=getenv("CS_ADAPTIVE_WIDTH")){const char* tall=getenv("CS_ADAPTIVE_HEIGHT");glview->setFrameSize(Max(360,Min(8192,atoi(wide))),tall?Max(600,Min(8192,atoi(tall))):900);}
		//glview->setFrameSize(640, 640 * 167 / 100);//WINDOWS
		if(const char* wide=getenv("CS_ADAPTIVE_WIDTH")){const char* tall=getenv("CS_ADAPTIVE_HEIGHT");glview->setFrameSize(Max(360,Min(8192,atoi(wide))),tall?Max(600,Min(8192,atoi(tall))):900);}
		//glview->setFrameSize(640, 640 * 167 / 100);//WINDOWS
		//glview->setFrameSize(640, 640 * 220 / 100);//WINDOWS
#endif

#else
		glview = GLViewImpl::create("Castle Survivor");
#endif

		
		director->setOpenGLView(glview);
	}
	
	auto frameSize = glview->getFrameSize();
	float designW = 640.0f;
	float designH = designW * frameSize.height / frameSize.width;
#if defined(CS_STEAM_PC)
    designH=850.0f;
#endif

	glview->setDesignResolutionSize(
		designW,
		designH,
		#if defined(CS_STEAM_PC)
        ResolutionPolicy::SHOW_ALL
#else
        ResolutionPolicy::FIXED_WIDTH
#endif
	);

	// turn on display FPS
	director->setDisplayStats(true);

	// set FPS. the default value is 1.0/60 if you don't call this
	//director->setAnimationInterval(1.0f / 60.0f);
	//director->setAnimationInterval(1.0f / 6.0f);
	//director->setAnimationInterval(1.0f / 20.0f);

	//CCLog("AppDelegate frameSize %f, %f", frameSize.width, frameSize.height); //디바이스 해상도
	//CCLog("AppDelegete director %f, %f", director->getWinSize().width, director->getWinSize().height); //개발 해상도 
	
																										  /*
	// if the frame's height is larger than the height of medium size.
	if (frameSize.height > mediumResolutionSize.height)
	{        
		director->setContentScaleFactor(MIN(largeResolutionSize.height/designResolutionSize.height, largeResolutionSize.width/designResolutionSize.width));
	}
	// if the frame's height is larger than the height of small size.
	else if (frameSize.height > smallResolutionSize.height)
	{        
		director->setContentScaleFactor(MIN(mediumResolutionSize.height/designResolutionSize.height, mediumResolutionSize.width/designResolutionSize.width));
	}
	// if the frame's height is smaller than the height of medium size.
	else
	{        
		director->setContentScaleFactor(MIN(smallResolutionSize.height/designResolutionSize.height, smallResolutionSize.width/designResolutionSize.width));
	}
	*/

	cocos2d::Device::setKeepScreenOn(true);

	register_all_packages();

	// create a scene. it's an autorelease object
	auto scene = Core::createScene();

	// run
	director->runWithScene(scene);

	return true;
}

// This function will be called when the app is inactive. Note, when receiving a phone call it is invoked.
void AppDelegate::applicationDidEnterBackground() {
	// Hidden, isolated UI verification still needs the rendering loop.
	if (getenv("CS_CASTLE_REVIEW_PATH")) return;
	//루프를 세우기 전에 남긴다. 세우고 나면 NetUpdate() 가 안 돌아서
	//쌓인 변경을 내보낼 기회가 없다.
	MergeRouletteSuspend();   //일반전/보스 습격의 현재 실제 상태를 먼저 남긴다
	NetSuspend();
	GameNotifications::background();

	Director::getInstance()->stopAnimation();

#if USE_AUDIO_ENGINE
	AudioEngine::pauseAll();
#elif USE_SIMPLE_AUDIO_ENGINE
	SimpleAudioEngine::getInstance()->pauseBackgroundMusic();
	SimpleAudioEngine::getInstance()->pauseAllEffects();
#endif
}

// this function will be called when the app is active again
void AppDelegate::applicationWillEnterForeground() {
	GameNotifications::cancel();

	Director::getInstance()->startAnimation();
	
#if USE_AUDIO_ENGINE
	AudioEngine::resumeAll();
#elif USE_SIMPLE_AUDIO_ENGINE
	SimpleAudioEngine::getInstance()->resumeBackgroundMusic();
	if (!SimpleAudioEngine::getInstance()->isBackgroundMusicPlaying())
		SimpleAudioEngine::getInstance()->resumeBackgroundMusic();
	SimpleAudioEngine::getInstance()->resumeAllEffects();
#endif
}
