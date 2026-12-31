/****************************************************************************
Copyright (c) 2015-2016 Chukong Technologies Inc.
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
package org.cocos2dx.cpp;

import android.os.Bundle;
import com.google.android.gms.ads.*;
import com.google.android.gms.ads.rewarded.*;
import com.google.android.ump.*;
import kr.bigpixel.cs.BuildConfig;

import org.cocos2dx.lib.Cocos2dxActivity;
import android.os.Build;
import android.view.WindowManager;
import android.view.WindowManager.LayoutParams;
import android.view.DisplayCutout;
import android.view.View;
import android.view.WindowInsets;
import androidx.window.java.layout.WindowInfoTrackerCallbackAdapter;
import androidx.window.layout.WindowInfoTracker;
import androidx.window.layout.WindowLayoutInfo;
import androidx.window.layout.DisplayFeature;
import androidx.window.layout.FoldingFeature;
import androidx.core.util.Consumer;

public class AppActivity extends Cocos2dxActivity {
    private static native void nativeAdaptiveSurface(int width,int height,float foldCenter,float foldWidth,float horizontalCenter,float horizontalWidth);
    private WindowInfoTrackerCallbackAdapter adaptiveTracker;
    private float adaptiveFoldCenter,adaptiveFoldWidth;
    private float adaptiveHorizontalCenter,adaptiveHorizontalWidth;
    private static volatile Boolean hapticCapability;
    public static boolean gameHapticsSupported(){
        final AppActivity a=instance;if(a==null)return false;
        if(hapticCapability!=null)return hapticCapability;
        try {
            final android.os.Vibrator motor;
            if(Build.VERSION.SDK_INT>=31){
                android.os.VibratorManager manager=(android.os.VibratorManager)a.getSystemService(android.content.Context.VIBRATOR_MANAGER_SERVICE);
                motor=manager==null?null:manager.getDefaultVibrator();
            }else motor=(android.os.Vibrator)a.getSystemService(android.content.Context.VIBRATOR_SERVICE);
            hapticCapability=motor!=null&&motor.hasVibrator();return hapticCapability;
        }catch(RuntimeException unavailable){return false;}
    }
    public static void gameLightHaptic(){
        final AppActivity a=instance;if(a==null||!gameHapticsSupported())return;
        a.runOnUiThread(()->{
            View surface=a.getGLSurfaceView();
            if(a.liveActivity()&&a.hasWindowFocus()&&surface!=null&&surface.isAttachedToWindow())
                surface.performHapticFeedback(android.view.HapticFeedbackConstants.CLOCK_TICK);
        });
    }
    public static float getWindowDensity(){return instance==null?1f:instance.getResources().getDisplayMetrics().density;}
    private void publishAdaptiveSurface(){
        final View surface=getGLSurfaceView();if(surface==null||surface.getWidth()<1||surface.getHeight()<1)return;
        final int w=surface.getWidth(),h=surface.getHeight();
        final float center=adaptiveFoldCenter,gap=adaptiveFoldWidth;
        final float horizontal=adaptiveHorizontalCenter,horizontalGap=adaptiveHorizontalWidth;
        runOnGLThread(()->nativeAdaptiveSurface(w,h,center,gap,horizontal,horizontalGap));
    }
    private final Consumer<WindowLayoutInfo> adaptiveListener=info->{
        adaptiveFoldCenter=adaptiveFoldWidth=0;
        adaptiveHorizontalCenter=adaptiveHorizontalWidth=0;
        final View surface=getGLSurfaceView();
        if(surface!=null&&surface.getWidth()>0){
            int[] location=new int[2];surface.getLocationInWindow(location);
            for(DisplayFeature feature:info.getDisplayFeatures())if(feature instanceof FoldingFeature){
                FoldingFeature fold=(FoldingFeature)feature;
                if(fold.getOrientation()==FoldingFeature.Orientation.HORIZONTAL&&fold.getState()==FoldingFeature.State.HALF_OPENED&&surface.getHeight()>0){
                    android.graphics.Rect r=fold.getBounds();
                    adaptiveHorizontalCenter=(r.exactCenterY()-location[1])/surface.getHeight();
                    adaptiveHorizontalWidth=r.height()/(float)surface.getHeight();
                }
                if(fold.getOrientation()==FoldingFeature.Orientation.VERTICAL&&
                    (fold.isSeparating()||fold.getOcclusionType()==FoldingFeature.OcclusionType.FULL)){
                    android.graphics.Rect r=fold.getBounds();
                    adaptiveFoldCenter=(r.exactCenterX()-location[0])/surface.getWidth();
                    adaptiveFoldWidth=r.width()/(float)surface.getWidth();
                }
            }
        }
        publishAdaptiveSurface();
    };
    private void adaptiveOrientation(){
        int orientation=getResources().getConfiguration().smallestScreenWidthDp>=600?
            android.content.pm.ActivityInfo.SCREEN_ORIENTATION_FULL_USER:android.content.pm.ActivityInfo.SCREEN_ORIENTATION_PORTRAIT;
        if(getRequestedOrientation()!=orientation)setRequestedOrientation(orientation);
    }
    @Override public void onConfigurationChanged(android.content.res.Configuration configuration){
        super.onConfigurationChanged(configuration);adaptiveOrientation();
        View surface=getGLSurfaceView();if(surface!=null)surface.post(this::publishAdaptiveSurface);
    }
    @Override protected void onStart(){
        super.onStart();
        if(adaptiveTracker==null)adaptiveTracker=new WindowInfoTrackerCallbackAdapter(WindowInfoTracker.getOrCreate(this));
        adaptiveTracker.addWindowLayoutInfoListener(this,androidx.core.content.ContextCompat.getMainExecutor(this),adaptiveListener);
    }
    @Override protected void onStop(){
        if(adaptiveTracker!=null)adaptiveTracker.removeWindowLayoutInfoListener(adaptiveListener);
        super.onStop();
    }
    public static boolean notificationsAllowed(){return instance!=null&&LocalReminders.allowed(instance);}
    public static void requestNotificationPermission(){
        final AppActivity a=instance;if(a!=null&&Build.VERSION.SDK_INT>=33)a.runOnUiThread(()->{
            if(a.liveActivity()&&!LocalReminders.allowed(a))a.requestPermissions(new String[]{android.Manifest.permission.POST_NOTIFICATIONS},501);
        });
    }
    public static void openNotificationSettings(){
        final AppActivity a=instance;if(a!=null)a.runOnUiThread(()->{
            android.content.Intent i=new android.content.Intent(Build.VERSION.SDK_INT>=26?android.provider.Settings.ACTION_APP_NOTIFICATION_SETTINGS:android.provider.Settings.ACTION_APPLICATION_DETAILS_SETTINGS);
            if(Build.VERSION.SDK_INT>=26)i.putExtra(android.provider.Settings.EXTRA_APP_PACKAGE,a.getPackageName());
            else i.setData(android.net.Uri.parse("package:"+a.getPackageName()));
            a.startActivity(i);
        });
    }
    public static void scheduleGameReminder(String title,String body,int seconds,int id){final AppActivity a=instance;if(a!=null)LocalReminders.schedule(a,title,body,seconds,id);}
    public static void cancelGameReminders(){final AppActivity a=instance;if(a!=null)LocalReminders.cancel(a);}
	private static native void nativeSocialAuthReturn(String url);
	@Override protected void onNewIntent(android.content.Intent intent) {
		super.onNewIntent(intent);
		if (intent == null || intent.getData() == null) return;
		android.net.Uri uri = intent.getData();
		if ("castlesurvivor".equals(uri.getScheme()) && "auth".equals(uri.getHost()) && "/complete".equals(uri.getPath())) {
			final String url = uri.toString();
			runOnGLThread(() -> nativeSocialAuthReturn(url));
		}
	}
	private static AppActivity instance;
	private static volatile int safeInsetTopPx;
	private static volatile int safeInsetBottomPx;
	private static native void nativeSafeInsetsChanged();

	private void updateSafeInsets(WindowInsets insets) {
		if (insets == null)
			return;

		int top = Math.max(insets.getSystemWindowInsetTop(), insets.getStableInsetTop());
		int bottom = Math.max(insets.getSystemWindowInsetBottom(), insets.getStableInsetBottom());
		if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.P) {
			DisplayCutout cutout = insets.getDisplayCutout();
			if (cutout != null) {
				top = Math.max(top, cutout.getSafeInsetTop());
				bottom = Math.max(bottom, cutout.getSafeInsetBottom());
			}
		}
		top = Math.max(0, top);
		bottom = Math.max(0, bottom);
		if (safeInsetTopPx != top || safeInsetBottomPx != bottom) {
			safeInsetTopPx = top;
			safeInsetBottomPx = bottom;
			// Insets can arrive after the first frame without a surface resize.
			// Commit the shared game layout between frames on its own thread.
			runOnGLThread(() -> nativeSafeInsetsChanged());
		}
	}

	public static int getSafeInsetTopPx() {
		if (instance != null && Build.VERSION.SDK_INT >= Build.VERSION_CODES.M)
			instance.updateSafeInsets(instance.getWindow().getDecorView().getRootWindowInsets());
		return safeInsetTopPx;
	}

	public static int getSafeInsetBottomPx() {
		if (instance != null && Build.VERSION.SDK_INT >= Build.VERSION_CODES.M)
			instance.updateSafeInsets(instance.getWindow().getDecorView().getRootWindowInsets());
		return safeInsetBottomPx;
	}

    @Override
    protected void onCreate(Bundle savedInstanceState) {
		instance = this;
        super.setEnableVirtualButton(false);
        super.onCreate(savedInstanceState);
        adaptiveOrientation();
        if(getGLSurfaceView()!=null){
            getGLSurfaceView().addOnLayoutChangeListener((v,l,t,r,b,ol,ot,oright,ob)->publishAdaptiveSurface());
            getGLSurfaceView().post(this::publishAdaptiveSurface);
        }
        if (!BuildConfig.OFFLINE_TEST) PlayBilling.init(this);
        // Workaround in https://stackoverflow.com/questions/16283079/re-launch-of-activity-on-home-button-but-only-the-first-time/16447508
        if (!isTaskRoot()) {
            // Android launched another instance of the root activity into an existing task
            //  so just quietly finish and go away, dropping the user back into the activity
            //  at the top of the stack (ie: the last state of this task)
            // Don't need to finish it again since it's finished in super.onCreate .
            return;
        }
        // Make sure we're running on Pie or higher to change cutout mode
        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.P) {
            // Enable rendering into the cutout area
            WindowManager.LayoutParams lp = getWindow().getAttributes();
            lp.layoutInDisplayCutoutMode = WindowManager.LayoutParams.LAYOUT_IN_DISPLAY_CUTOUT_MODE_SHORT_EDGES;
            getWindow().setAttributes(lp);
        }
        // DO OTHER INITIALIZATION BELOW
		if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.M) {
			getWindow().getDecorView().setOnApplyWindowInsetsListener(
				new View.OnApplyWindowInsetsListener() {
					@Override
					public WindowInsets onApplyWindowInsets(View view, WindowInsets insets) {
						updateSafeInsets(insets);
						return insets;
					}
				});
			getWindow().getDecorView().requestApplyInsets();
		}
        
    }

	@Override
	protected void onResume() {
		super.onResume();
		if (!BuildConfig.OFFLINE_TEST) PlayBilling.resume(this);
	}

	@Override
	protected void onDestroy() {
		if (!BuildConfig.OFFLINE_TEST) PlayBilling.shutdown(this);
		if (instance == this) {
            adHandler.removeCallbacksAndMessages(null);
            ++loadGeneration; cachedRewarded = null;
            if (rewardedToken != 0) { rewardEvent(rewardedToken, 3); rewardedToken = 0; }
            instance = null;
        }
		super.onDestroy();
	}

    private static native void nativeRewardedEvent(long token, int event);
    // UI-thread cache; only this small state value crosses to the Cocos GL thread.
    // -2: not configured, 0: idle, 1: loading, 2: ready, 3: showing,
    // 4: retry backoff, 5: consent unavailable.
    private volatile int rewardedState;
    private long rewardedToken, loadedAt, retryAt;
    private int loadGeneration, failedLoads;
    private boolean consentStarted, consentReady, sdkStarted, sdkReady;
    private volatile boolean privacyOptionsRequired;
    private boolean privacyFormShowing;
    public static boolean adPrivacyOptionsRequired() {
        final AppActivity a=instance;return a!=null&&a.privacyOptionsRequired&&!a.rewardedUnit().isEmpty();
    }
    private void updatePrivacyEntry(ConsentInformation consent) {
        privacyOptionsRequired=consent.getPrivacyOptionsRequirementStatus()==ConsentInformation.PrivacyOptionsRequirementStatus.REQUIRED;
    }
    public static void showAdPrivacyOptions() {
        final AppActivity a=instance;if(a==null)return;
        a.runOnUiThread(()->{
            if(!a.liveActivity()||!a.privacyOptionsRequired||a.rewardedToken!=0||a.privacyFormShowing)return;
            a.privacyFormShowing=true;
            // Invalidate every cached/in-flight ad before changing consent.
            ++a.loadGeneration;a.cachedRewarded=null;a.rewardedState=5;a.consentReady=false;
            UserMessagingPlatform.showPrivacyOptionsForm(a,error->{
                if(!a.liveActivity())return;
                a.privacyFormShowing=false;++a.loadGeneration;a.cachedRewarded=null;
                final ConsentInformation consent=UserMessagingPlatform.getConsentInformation(a);
                a.updatePrivacyEntry(consent);a.consentReady=consent.canRequestAds();
                a.rewardedState=a.consentReady?0:5;
                if(a.consentReady)a.warmRewarded();
            });
        });
    }
    private RewardedAd cachedRewarded;
    private final android.os.Handler adHandler = new android.os.Handler(android.os.Looper.getMainLooper());
    private String rewardedUnit() {
        if (BuildConfig.OFFLINE_TEST) return "";
        return BuildConfig.DEBUG ? "ca-app-pub-3940256099942544/5224354917" : BuildConfig.REWARDED_AD_UNIT;
    }
    public static int rewardedAdStatus() {
        final AppActivity activity = instance;
        if (activity == null || activity.rewardedUnit().isEmpty()) return -2;
        activity.runOnUiThread(activity::warmRewarded);
        return activity.rewardedState;
    }
    public static boolean rewardedAdsAvailable() { return rewardedAdStatus() == 2; }
    private boolean liveActivity() { return instance == this && !isFinishing() && !isDestroyed(); }
    private void rewardEvent(long token, int event) {
        runOnGLThread(() -> nativeRewardedEvent(token, event));
    }
    public static void requestRewardedAd(long token) {
        final AppActivity activity = instance;
        if (activity != null) activity.runOnUiThread(() -> activity.showRewarded(token));
    }
    private void warmRewarded() {
        if (!liveActivity() || rewardedToken != 0 || privacyFormShowing || rewardedUnit().isEmpty()) return;
        final long now = android.os.SystemClock.elapsedRealtime();
        if (cachedRewarded != null && now - loadedAt < 55 * 60 * 1000L) { rewardedState = 2; return; }
        cachedRewarded = null;
        if (now < retryAt) { rewardedState = 4; return; }
        if (!consentReady) {
            if (consentStarted) return;
            consentStarted = true; rewardedState = 1;
            if (BuildConfig.DEBUG) { consentReady = true; warmRewarded(); return; }
            final ConsentInformation consent = UserMessagingPlatform.getConsentInformation(this);
            consent.requestConsentInfoUpdate(this, new ConsentRequestParameters.Builder().build(),
                () -> UserMessagingPlatform.loadAndShowConsentFormIfRequired(this, error -> {
                    if (!liveActivity()) return;
                    updatePrivacyEntry(consent);
                    consentReady = consent.canRequestAds();
                    if (consentReady) warmRewarded(); else rewardedState = 5;
                }), error -> {
                    if (!liveActivity()) return;
                    updatePrivacyEntry(consent);
                    consentReady = consent.canRequestAds();
                    if (consentReady) warmRewarded(); else rewardedState = 5;
                });
            return;
        }
        if (!sdkReady) {
            if (sdkStarted) return;
            sdkStarted = true; rewardedState = 1;
            MobileAds.initialize(this, status -> runOnUiThread(() -> {
                if (liveActivity()) { sdkReady = true; rewardedState = 0; warmRewarded(); }
            }));
            return;
        }
        if (rewardedState == 1) return;
        rewardedState = 1;
        final int generation = ++loadGeneration;
        adHandler.postDelayed(() -> {
            if (liveActivity() && loadGeneration == generation && rewardedState == 1) {
                ++loadGeneration; failedLoad();
            }
        }, 30000);
        RewardedAd.load(this, rewardedUnit(), new AdRequest.Builder().build(), new RewardedAdLoadCallback() {
            @Override public void onAdFailedToLoad(LoadAdError error) {
                if (liveActivity() && loadGeneration == generation) failedLoad();
            }
            @Override public void onAdLoaded(RewardedAd ad) {
                if (!liveActivity() || loadGeneration != generation) return;
                cachedRewarded = ad; loadedAt = android.os.SystemClock.elapsedRealtime();
                failedLoads = 0; rewardedState = 2;
            }
        });
    }
    private void failedLoad() {
        ++loadGeneration;
        cachedRewarded = null; rewardedState = 4;
        retryAt = android.os.SystemClock.elapsedRealtime() + Math.min(60000L, 5000L << Math.min(failedLoads++, 4));
    }
    private void finishRewarded(long token, int event) {
        if (rewardedToken != token) return;
        rewardedToken = 0; rewardedState = 0;
        rewardEvent(token, event);
        warmRewarded();
    }
    private void showRewarded(long token) {
        if (!liveActivity() || rewardedToken != 0 || rewardedState != 2 || cachedRewarded == null
                || android.os.SystemClock.elapsedRealtime() - loadedAt >= 55 * 60 * 1000L) {
            rewardEvent(token, 3); warmRewarded(); return;
        }
        final RewardedAd ad = cachedRewarded;
        cachedRewarded = null; rewardedToken = token; rewardedState = 3;
        ad.setFullScreenContentCallback(new FullScreenContentCallback() {
            @Override public void onAdDismissedFullScreenContent() { finishRewarded(token, 2); }
            @Override public void onAdFailedToShowFullScreenContent(AdError error) { finishRewarded(token, 3); }
        });
        // Completion is the only reward event. Closing/clicking/loading are never grants.
        ad.show(this, reward -> rewardEvent(token, 1));
    }
}
