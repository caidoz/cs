/****************************************************************************
 Copyright (c) 2017-2018 Xiamen Yaji Software Co., Ltd.
 
 http://www.cocos2d-x.org
 
 Permission is hereby granted, free of charge, to any person obtaining a copy
 of this software and associated documentation files (the "Software"), to deal
 in the Software without restriction, including without limitation the rights
 to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 copies of the Software, and to permit persons to whom the Software is
 furnished to do so, subject to the following conditions:
 
 The above copyright notice and this permission notice shall be included in
 all copies or substantial portions of the Software.
 
 THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
 THE SOFTWARE.
 ****************************************************************************/

#include "main.h"
#include <mmsystem.h>
#include "AppDelegate.h"
#include "cocos2d.h"
#include "Func_Net.h"
#include <cstdlib>
#include <crtdbg.h>
#include "MergeRouletteCrashReview.h"

USING_NS_CC;

#pragma comment(lib,"winmm.lib")
namespace {
// Read the existing application interval; Director/background changes still
// own the target. No renderer or native simulation updates are skipped.
struct NativeApplicationClock: cocos2d::Application {
 static LONGLONG interval(){auto member=&NativeApplicationClock::_animationInterval;return std::max(1LL,(cocos2d::Application::getInstance()->*member).QuadPart);}
};
struct NativeRenderConfiguration: cocos2d::Configuration {
 static void disableVao(){auto field=&NativeRenderConfiguration::_supportsShareableVAO;cocos2d::Configuration::getInstance()->*field=false;cocos2d::GL::bindVAO(0);}
};
int RunNativeFrameLoop(AppDelegate& app){
 TIMECAPS caps;UINT resolution=0;
 if(timeGetDevCaps(&caps,sizeof(caps))==TIMERR_NOERROR){resolution=std::min(std::max(caps.wPeriodMin,1u),caps.wPeriodMax);timeBeginPeriod(resolution);}
 app.initGLContextAttrs();
 if(!app.applicationDidFinishLaunching()){if(resolution)timeEndPeriod(resolution);return 1;}
 const char* vendor=(const char*)glGetString(GL_VENDOR);
 const std::string rendererVendor=vendor?vendor:"";
 const bool amd=rendererVendor.find("ATI")!=std::string::npos||rendererVendor.find("AMD")!=std::string::npos;
 if(std::getenv("CS_NATIVE_NO_VAO")||(amd&&!std::getenv("CS_NATIVE_USE_VAO")))NativeRenderConfiguration::disableVao();
 auto* director=cocos2d::Director::getInstance();auto* view=director->getOpenGLView();view->retain();
 const char* loopProfile=std::getenv("CS_NATIVE_LOOP_PROFILE");
 LARGE_INTEGER drawStart={},drawEnd={},updateStart={},updateEnd={};
 if(loopProfile){
  director->getEventDispatcher()->addCustomEventListener(cocos2d::Director::EVENT_BEFORE_UPDATE,[&](cocos2d::EventCustom*){QueryPerformanceCounter(&updateStart);});
  director->getEventDispatcher()->addCustomEventListener(cocos2d::Director::EVENT_AFTER_UPDATE,[&](cocos2d::EventCustom*){QueryPerformanceCounter(&updateEnd);});
  director->getEventDispatcher()->addCustomEventListener(cocos2d::Director::EVENT_BEFORE_DRAW,[&](cocos2d::EventCustom*){QueryPerformanceCounter(&drawStart);});
  director->getEventDispatcher()->addCustomEventListener(cocos2d::Director::EVENT_AFTER_DRAW,[&](cocos2d::EventCustom*){QueryPerformanceCounter(&drawEnd);});
 }
 int profileCount=0;double profileLoop=0,profileDraw=0,profilePoll=0,profileBefore=0,profileAfter=0,profileUpdate=0,profileClear=0;
 LARGE_INTEGER frequency,last,now;QueryPerformanceFrequency(&frequency);QueryPerformanceCounter(&last);last.QuadPart-=NativeApplicationClock::interval();
 while(!view->windowShouldClose()){
  QueryPerformanceCounter(&now);const LONGLONG target=NativeApplicationClock::interval(),elapsed=now.QuadPart-last.QuadPart;
  if(elapsed>=target){
   // Keep the deadline after a small overrun instead of permanently adding
   // that overrun to every following frame. Long pauses never cause bursts:
   // retain at most one frame of debt, then resynchronize to real time.
   last.QuadPart+=target;if(now.QuadPart-last.QuadPart>target)last=now;
   LARGE_INTEGER begin={},rendered={},polled={};if(loopProfile)QueryPerformanceCounter(&begin);
   director->mainLoop();if(loopProfile)QueryPerformanceCounter(&rendered);
   view->pollEvents();
   if(loopProfile){
    QueryPerformanceCounter(&polled);const double ms=1000./frequency.QuadPart;
    profileLoop+=(rendered.QuadPart-begin.QuadPart)*ms;profilePoll+=(polled.QuadPart-rendered.QuadPart)*ms;
    profileDraw+=(drawEnd.QuadPart-drawStart.QuadPart)*ms;
    profileBefore+=(drawStart.QuadPart-begin.QuadPart)*ms;profileAfter+=(rendered.QuadPart-drawEnd.QuadPart)*ms;
    profileUpdate+=(updateEnd.QuadPart-updateStart.QuadPart)*ms;profileClear+=(drawStart.QuadPart-updateEnd.QuadPart)*ms;
    if(++profileCount==300){if(FILE* file=std::fopen(loopProfile,"a")){std::fprintf(file,"main_loop_ms=%.3f before_draw_ms=%.3f update_ms=%.3f clear_ms=%.3f draw_ms=%.3f after_draw_ms=%.3f poll_ms=%.3f frames=300\n",profileLoop/300,profileBefore/300,profileUpdate/300,profileClear/300,profileDraw/300,profileAfter/300,profilePoll/300);std::fclose(file);}profileCount=0;profileLoop=profileDraw=profilePoll=profileBefore=profileAfter=profileUpdate=profileClear=0;}
   }
  }else{
   const LONGLONG wait=(target-elapsed)*1000/frequency.QuadPart-1;
   if(wait>1)Sleep((DWORD)wait);
  }
 }
 if(view->isOpenGLReady()){director->end();director->mainLoop();}
 view->release();if(resolution)timeEndPeriod(resolution);return 0;
}
}

int WINAPI _tWinMain(HINSTANCE hInstance,
                       HINSTANCE hPrevInstance,
                       LPTSTR    lpCmdLine,
                       int       nCmdShow)
{
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

    if (getenv("CS_MERGE_REVIEW")) {
        SetUnhandledExceptionFilter(MergeReviewCrash);
        if(const char* path=getenv("CS_MERGE_REVIEW_PATH")) FileUtils::getInstance()->setWritablePath(path);
    }

    // Explicit headless verification: never reads or writes the player's save.
    if (getenv("CS_CASTLE_PROTOCOL_TEST"))
        return NetCastleProtocolSelfTest() ? 0 : 1;

    // Isolated preview storage and non-modal CRT diagnostics for automated checks.
    if (const char* reviewPath = getenv("CS_CASTLE_REVIEW_PATH")) {
        FileUtils::getInstance()->setWritablePath(reviewPath);
#ifdef _DEBUG
        std::string report = std::string(reviewPath) + "startup-crt.log";
        HANDLE reportFile = CreateFileA(report.c_str(), GENERIC_WRITE,
            FILE_SHARE_READ, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (reportFile != INVALID_HANDLE_VALUE) {
            _CrtSetReportMode(_CRT_WARN, _CRTDBG_MODE_FILE);
            _CrtSetReportMode(_CRT_ERROR, _CRTDBG_MODE_FILE);
            _CrtSetReportMode(_CRT_ASSERT, _CRTDBG_MODE_FILE);
            _CrtSetReportFile(_CRT_WARN, (_HFILE)reportFile);
            _CrtSetReportFile(_CRT_ERROR, (_HFILE)reportFile);
            _CrtSetReportFile(_CRT_ASSERT, (_HFILE)reportFile);
        }
#endif
    }
#if defined(_DEBUG) || defined(CS_NATIVE_QA_BUILD)
    // Account-owned files (including the IAP journal) load during Core::init,
    // before NetInit runs on the first frame. Select the isolated account now.
    if (const char* accountPath = getenv("CS_QA_ACCOUNT_PATH"))
        FileUtils::getInstance()->setWritablePath(accountPath);
#endif

#if defined(CS_STEAM_PC)
    // Support Steam, a shortcut or a launch from an unrelated working directory.
    wchar_t module[MAX_PATH]={};GetModuleFileNameW(nullptr,module,MAX_PATH);
    if(wchar_t* end=wcsrchr(module,L'\\')){*(end+1)=0;std::wstring resources=std::wstring(module)+L"Resources";
        if(GetFileAttributesW(resources.c_str())!=INVALID_FILE_ATTRIBUTES)SetCurrentDirectoryW(resources.c_str());}
#endif
    // create the application instance
    AppDelegate app;
    return RunNativeFrameLoop(app);
}
