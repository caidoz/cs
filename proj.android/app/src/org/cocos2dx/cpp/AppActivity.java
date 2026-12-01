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

public class AppActivity extends Cocos2dxActivity {
	private static AppActivity instance;
	private static int safeInsetTopPx;
	private static int safeInsetBottomPx;

	private void updateSafeInsets(WindowInsets insets) {
		if (insets == null)
			return;

		int top = insets.getSystemWindowInsetTop();
		int bottom = Math.max(insets.getSystemWindowInsetBottom(), insets.getStableInsetBottom());
		if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.P) {
			DisplayCutout cutout = insets.getDisplayCutout();
			if (cutout != null) {
				top = Math.max(top, cutout.getSafeInsetTop());
				bottom = Math.max(bottom, cutout.getSafeInsetBottom());
			}
		}
		safeInsetTopPx = Math.max(0, top);
		safeInsetBottomPx = Math.max(0, bottom);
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
	protected void onDestroy() {
		if (instance == this) {
            if (rewardedToken != 0) finishRewarded(rewardedToken, 3);
            instance = null;
        }
		super.onDestroy();
	}

    private static native void nativeRewardedEvent(long token, int event);
    public static boolean rewardedAdsAvailable() { return BuildConfig.DEBUG || !BuildConfig.REWARDED_AD_UNIT.isEmpty(); }
    private long rewardedToken;
    private void rewardEvent(long token, int event) {
        runOnGLThread(() -> nativeRewardedEvent(token, event));
    }
    // Calls originate from the Cocos GL thread. All SDK/consent calls run on Android UI.
    public static void requestRewardedAd(long token) {
        final AppActivity activity = instance;
        if (activity == null) return;
        activity.runOnUiThread(() -> activity.prepareRewarded(token));
    }
    private void prepareRewarded(long token) {
        if (rewardedToken != 0 || isFinishing()) { rewardEvent(token, 3); return; }
        final String unit = BuildConfig.DEBUG
            ? "ca-app-pub-3940256099942544/5224354917" : BuildConfig.REWARDED_AD_UNIT;
        if (unit.isEmpty()) { rewardEvent(token, 3); return; }
        rewardedToken = token;
        // Development builds use Google's sample unit exclusively, never live inventory.
        if (BuildConfig.DEBUG) { loadRewarded(token, unit); return; }
        final ConsentInformation consent = UserMessagingPlatform.getConsentInformation(this);
        consent.requestConsentInfoUpdate(this, new ConsentRequestParameters.Builder().build(),
            () -> UserMessagingPlatform.loadAndShowConsentFormIfRequired(this, error -> {
                if (consent.canRequestAds()) loadRewarded(token, unit);
                else finishRewarded(token, 3);
            }), error -> {
                if (consent.canRequestAds()) loadRewarded(token, unit);
                else finishRewarded(token, 3);
            });
    }
    private void finishRewarded(long token, int event) {
        if (rewardedToken != token) return;
        rewardedToken = 0;
        rewardEvent(token, event);
    }
    private void loadRewarded(long token, String unit) {
        MobileAds.initialize(this, status -> runOnUiThread(() -> {
            if (rewardedToken != token || isFinishing()) { finishRewarded(token, 3); return; }
            RewardedAd.load(this, unit, new AdRequest.Builder().build(), new RewardedAdLoadCallback() {
                @Override public void onAdFailedToLoad(LoadAdError error) { finishRewarded(token, 3); }
                @Override public void onAdLoaded(RewardedAd ad) {
                    if (rewardedToken != token || isFinishing()) { finishRewarded(token, 3); return; }
                    ad.setFullScreenContentCallback(new FullScreenContentCallback() {
                        @Override public void onAdDismissedFullScreenContent() { finishRewarded(token, 2); }
                        @Override public void onAdFailedToShowFullScreenContent(AdError error) { finishRewarded(token, 3); }
                    });
                    // Closing/loading/showing never grants rewards. Only this completion callback does.
                    ad.show(AppActivity.this, reward -> rewardEvent(token, 1));
                }
            });
        }));
    }

}
