package org.cocos2dx.cpp;

import android.app.Activity;
import android.os.Handler;
import android.os.Looper;

import com.android.billingclient.api.AcknowledgePurchaseParams;
import com.android.billingclient.api.BillingClient;
import com.android.billingclient.api.BillingClientStateListener;
import com.android.billingclient.api.BillingFlowParams;
import com.android.billingclient.api.BillingResult;
import com.android.billingclient.api.ConsumeParams;
import com.android.billingclient.api.PendingPurchasesParams;
import com.android.billingclient.api.ProductDetails;
import com.android.billingclient.api.Purchase;
import com.android.billingclient.api.QueryProductDetailsParams;
import com.android.billingclient.api.QueryPurchasesParams;

import java.util.ArrayDeque;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.HashMap;
import java.util.HashSet;
import java.util.List;
import java.util.Map;
import java.util.Set;

// Google Play 결제. C++ 의 Func_Iap.cpp 가 아래 static 함수만 부른다.
//
//   buy(id)              결제창을 연다
//   poll()               결과를 한 줄씩 꺼낸다 (OK/CANCEL/FAIL/IDLE)
//   finish(order, ok)    서버가 답한 뒤 소비/승인한다
//   info()               상품 이름과 가격(스토어가 현지화한 것)
//
// 서버가 지급을 끝내기 전에는 소비하지도 승인하지도 않는다. 그 사이에 앱이
// 죽어도 Play 가 다음 실행에 같은 구매를 다시 내놓는다(scan).
public final class PlayBilling {
    private PlayBilling() {}

    // Play Console 의 상품 ID 와 같다(docs/store/play_products_*.csv).
    private static final String[] IDS = {
        "coin_01", "coin_02", "coin_03", "coin_04", "coin_05", "coin_06",
        "starter", "pass_adventure", "pass_collection", "pass_boss",
        "growth_robin", "growth_diana", "growth_maxx", "grid_32",
    };
    // 한 번만 사는 것은 소비하지 않고 승인만 한다. 나머지는 소비해 다시 살 수 있게 한다.
    private static final Set<String> KEEP = new HashSet<>(Arrays.asList(
        "starter", "growth_robin", "growth_diana", "growth_maxx", "grid_32"));

    private static final Object LOCK = new Object();
    private static final Handler MAIN = new Handler(Looper.getMainLooper());

    private static BillingClient client;
    private static Activity activity;
    private static boolean ready;
    private static boolean scanned;
    private static boolean connecting;
    private static String live;                       // 결제창이 열려 있는 상품
    private static final Map<String, ProductDetails> details = new HashMap<>();
    private static final Map<String, Purchase> open = new HashMap<>();   // 서버 답을 기다리는 구매
    private static final Set<String> announced = new HashSet<>();
    private static final Set<String> ignored = new HashSet<>();          // 서버가 거절한 토큰
    private static final ArrayDeque<String> events = new ArrayDeque<>();

    public static void init(Activity a) {
        synchronized (LOCK) {
            activity = a;
            if (client != null) return;
            client = BillingClient.newBuilder(a.getApplicationContext())
                .setListener((result, list) -> onPurchases(result, list))
                .enablePendingPurchases(PendingPurchasesParams.newBuilder().enableOneTimeProducts().build())
                .enableAutoServiceReconnection()
                .build();
        }
        connect();
    }

    public static void shutdown(Activity a) {
        synchronized (LOCK) {
            if (activity == a) activity = null;
        }
    }

    public static void resume(Activity a) {
        synchronized (LOCK) {
            activity = a;
            if (!ready) { connect(); return; }
        }
        scan();
    }

    private static void connect() {
        final BillingClient c;
        synchronized (LOCK) {
            if (client == null || ready || connecting) return;
            connecting = true;
            c = client;
        }
        c.startConnection(new BillingClientStateListener() {
            @Override public void onBillingSetupFinished(BillingResult r) {
                boolean ok = r.getResponseCode() == BillingClient.BillingResponseCode.OK;
                synchronized (LOCK) { connecting = false; ready = ok; }
                if (ok) { queryDetails(); scan(); }
                else MAIN.postDelayed(PlayBilling::connect, 15000);
            }
            @Override public void onBillingServiceDisconnected() {
                synchronized (LOCK) { connecting = false; ready = false; scanned = false; }
                MAIN.postDelayed(PlayBilling::connect, 5000);
            }
        });
    }

    private static void queryDetails() {
        final BillingClient c;
        synchronized (LOCK) { c = client; }
        if (c == null) return;
        List<QueryProductDetailsParams.Product> list = new ArrayList<>();
        for (String id : IDS) {
            list.add(QueryProductDetailsParams.Product.newBuilder()
                .setProductId(id).setProductType(BillingClient.ProductType.INAPP).build());
        }
        c.queryProductDetailsAsync(QueryProductDetailsParams.newBuilder().setProductList(list).build(),
            (result, found) -> {
                if (result.getResponseCode() != BillingClient.BillingResponseCode.OK) return;
                synchronized (LOCK) {
                    for (ProductDetails d : found.getProductDetailsList()) details.put(d.getProductId(), d);
                }
            });
    }

    // 아직 소비/승인하지 못한 구매를 모두 다시 꺼낸다.
    private static void scan() {
        final BillingClient c;
        synchronized (LOCK) { c = client; }
        if (c == null) return;
        c.queryPurchasesAsync(QueryPurchasesParams.newBuilder()
            .setProductType(BillingClient.ProductType.INAPP).build(), (result, list) -> {
                if (result.getResponseCode() != BillingClient.BillingResponseCode.OK) return;
                synchronized (LOCK) {
                    for (Purchase p : list) handle(p);
                    scanned = true;
                }
            });
    }

    private static boolean known(String id) {
        for (String s : IDS) if (s.equals(id)) return true;
        return false;
    }

    private static String keyOf(Purchase p) {
        String o = p.getOrderId();
        return (o == null || o.isEmpty()) ? "token:" + p.getPurchaseToken() : o;
    }

    // LOCK 안에서 부른다.
    private static void handle(Purchase p) {
        if (p.getProducts().isEmpty()) return;
        String id = p.getProducts().get(0);
        if (!known(id)) return;
        if (p.getPurchaseState() == Purchase.PurchaseState.PURCHASED) {
            if (ignored.contains(p.getPurchaseToken())) return;
            String key = keyOf(p);
            open.put(key, p);
            if (announced.add(key)) events.add("OK\t" + id + "\t" + key + "\t" + p.getPurchaseToken());
        } else if (id.equals(live)) {
            // 승인 대기(PENDING)다. 아직 돈이 나가지 않았다. 끝나면 scan 이 다시 내놓는다.
            live = null;
            events.add("FAIL\t" + id);
        }
    }

    private static void onPurchases(BillingResult result, List<Purchase> list) {
        int code = result.getResponseCode();
        boolean again = false;
        synchronized (LOCK) {
            String was = live;
            if (code == BillingClient.BillingResponseCode.OK && list != null) {
                for (Purchase p : list) handle(p);
                live = null;
            } else if (code == BillingClient.BillingResponseCode.USER_CANCELED) {
                live = null;
                if (was != null) events.add("CANCEL\t" + was);
            } else if (code == BillingClient.BillingResponseCode.ITEM_ALREADY_OWNED) {
                live = null;
                again = true;   // 이미 가진 구매가 남아 있다. scan 이 서버 지급으로 이어 준다.
                if (was != null) events.add("FAIL\t" + was);
            } else {
                live = null;
                if (was != null) events.add("FAIL\t" + was);
            }
        }
        if (again) scan();
    }

    public static boolean buy(final String id) {
        final BillingClient c;
        final Activity a;
        final ProductDetails d;
        synchronized (LOCK) {
            c = client; a = activity; d = details.get(id);
            if (c == null || a == null || !ready || d == null || live != null) return false;
            live = id;
        }
        a.runOnUiThread(() -> {
            BillingResult r = c.launchBillingFlow(a, BillingFlowParams.newBuilder()
                .setProductDetailsParamsList(java.util.Collections.singletonList(
                    BillingFlowParams.ProductDetailsParams.newBuilder().setProductDetails(d).build()))
                .build());
            if (r.getResponseCode() != BillingClient.BillingResponseCode.OK) {
                synchronized (LOCK) { live = null; events.add("FAIL\t" + id); }
            }
        });
        return true;
    }

    // 한 줄: "OK\t상품\t거래ID\t토큰", "CANCEL\t상품", "FAIL\t상품", "IDLE", 없으면 "".
    public static String poll() {
        synchronized (LOCK) {
            String e = events.poll();
            if (e != null) return e;
            return (ready && scanned && live == null) ? "IDLE" : "";
        }
    }

    // 서버가 끝냈다. ok 면 소비/승인하고, 아니면 이번 실행에서는 다시 내놓지 않는다.
    public static void finish(String key, boolean ok) {
        final BillingClient c;
        final Purchase p;
        synchronized (LOCK) {
            p = open.remove(key);
            announced.remove(key);
            c = client;
            if (p == null) return;
            if (!ok) { ignored.add(p.getPurchaseToken()); return; }
        }
        if (c == null) return;
        if (KEEP.contains(p.getProducts().get(0))) {
            if (p.isAcknowledged()) return;
            c.acknowledgePurchase(AcknowledgePurchaseParams.newBuilder()
                .setPurchaseToken(p.getPurchaseToken()).build(), r -> { });
        } else {
            c.consumeAsync(ConsumeParams.newBuilder()
                .setPurchaseToken(p.getPurchaseToken()).build(), (r, token) -> { });
        }
    }

    // 줄마다 "상품\t이름\t가격".
    public static String info() {
        StringBuilder b = new StringBuilder();
        synchronized (LOCK) {
            for (ProductDetails d : details.values()) {
                ProductDetails.OneTimePurchaseOfferDetails o = d.getOneTimePurchaseOfferDetails();
                if (o == null) continue;
                b.append(d.getProductId()).append('\t').append(d.getName().replace('\t', ' ').replace('\n', ' '))
                    .append('\t').append(o.getFormattedPrice().replace('\t', ' ')).append('\n');
            }
        }
        return b.toString();
    }
}
