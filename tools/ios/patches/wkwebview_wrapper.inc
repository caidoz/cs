// CS_WK_WEBVIEW_WRAPPER_BEGIN
/****************************************************************************
 Copyright (c) 2014-2016 Chukong Technologies Inc.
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

@interface UIWebViewWrapper () <WKNavigationDelegate, WKUIDelegate>
@property(nonatomic, retain) WKWebView *wkWebView;
@property(nonatomic, retain) WKUserScript *viewportScript;
@property(nonatomic, copy) NSString *jsScheme;
@property(nonatomic) BOOL fitToPage;
- (void)notifyFailure:(WKWebView *)view error:(NSError *)error;
@end

@implementation UIWebViewWrapper

+ (instancetype)newWebViewWrapper {
    return [[self alloc] init];
}

- (instancetype)init {
    self = [super init];
    if (self) {
        self.shouldStartLoading = nullptr;
        self.didFinishLoading = nullptr;
        self.didFailLoading = nullptr;
        self.onJsCallback = nullptr;
        self.fitToPage = NO;
    }
    return self;
}

- (void)dealloc {
    self.wkWebView.navigationDelegate = nil;
    self.wkWebView.UIDelegate = nil;
    [self.wkWebView stopLoading];
    [self.wkWebView removeFromSuperview];
    self.wkWebView = nil;
    self.viewportScript = nil;
    self.jsScheme = nil;
    [super dealloc];
}

- (void)setupWebView {
    if (!self.wkWebView) {
        WKWebViewConfiguration *configuration = [[[WKWebViewConfiguration alloc] init] autorelease];
        self.wkWebView = [[[WKWebView alloc] initWithFrame:CGRectZero configuration:configuration] autorelease];
        self.wkWebView.navigationDelegate = self;
        self.wkWebView.UIDelegate = self;
    }
    if (!self.wkWebView.superview) {
        auto view = cocos2d::Director::getInstance()->getOpenGLView();
        auto eaglview = (CCEAGLView *)view->getEAGLView();
        [eaglview addSubview:self.wkWebView];
    }
}

- (void)setVisible:(bool)visible {
    [self setupWebView];
    self.wkWebView.hidden = !visible;
}

- (void)setBounces:(bool)bounces {
    [self setupWebView];
    self.wkWebView.scrollView.bounces = bounces;
}

- (void)setOpacityWebView:(float)opacity {
    [self setupWebView];
    self.wkWebView.alpha = opacity;
    self.wkWebView.opaque = NO;
}

- (float)getOpacityWebView {
    return self.wkWebView.alpha;
}

- (void)setBackgroundTransparent {
    [self setupWebView];
    self.wkWebView.opaque = NO;
    self.wkWebView.backgroundColor = [UIColor clearColor];
    self.wkWebView.scrollView.backgroundColor = [UIColor clearColor];
}

- (void)setFrameWithX:(float)x y:(float)y width:(float)width height:(float)height {
    [self setupWebView];
    CGRect frame = CGRectMake(x, y, width, height);
    if (!CGRectEqualToRect(self.wkWebView.frame, frame)) self.wkWebView.frame = frame;
}

- (void)setJavascriptInterfaceScheme:(const std::string &)scheme {
    self.jsScheme = [NSString stringWithUTF8String:scheme.c_str()];
}

- (void)loadData:(const std::string &)data MIMEType:(const std::string &)MIMEType textEncodingName:(const std::string &)encodingName baseURL:(const std::string &)baseURL {
    [self setupWebView];
    [self.wkWebView loadData:[NSData dataWithBytes:data.data() length:data.size()]
                   MIMEType:@(MIMEType.c_str())
      characterEncodingName:@(encodingName.c_str())
                    baseURL:WebViewBaseURL(baseURL)];
}

- (void)loadHTMLString:(const std::string &)string baseURL:(const std::string &)baseURL {
    [self setupWebView];
    [self.wkWebView loadHTMLString:@(string.c_str()) baseURL:WebViewBaseURL(baseURL)];
}

- (void)loadUrl:(const std::string &)urlString cleanCachedData:(BOOL)needCleanCachedData {
    [self setupWebView];
    NSURL *url = [NSURL URLWithString:@(urlString.c_str())];
    if (!url || !url.scheme.length) {
        const auto callback = self.didFailLoading;
        if (callback) callback(urlString);
        return;
    }
    NSURLRequest *request = needCleanCachedData
        ? [NSURLRequest requestWithURL:url cachePolicy:NSURLRequestReloadIgnoringLocalCacheData timeoutInterval:60]
        : [NSURLRequest requestWithURL:url];
    [self.wkWebView loadRequest:request];
}

- (void)loadFile:(const std::string &)filePath {
    [self setupWebView];
    NSURL *url = [NSURL fileURLWithPath:@(filePath.c_str())];
    [self.wkWebView loadFileURL:url allowingReadAccessToURL:[url URLByDeletingLastPathComponent]];
}

- (void)stopLoading { [self.wkWebView stopLoading]; }
- (void)reload { [self.wkWebView reload]; }
- (BOOL)canGoForward { return self.wkWebView.canGoForward; }
- (BOOL)canGoBack { return self.wkWebView.canGoBack; }
- (void)goBack { [self.wkWebView goBack]; }
- (void)goForward { [self.wkWebView goForward]; }

- (void)evaluateJS:(const std::string &)js {
    [self setupWebView];
    [self.wkWebView evaluateJavaScript:@(js.c_str()) completionHandler:nil];
}

- (void)setScalesPageToFit:(const bool)scalesPageToFit {
    [self setupWebView];
    self.fitToPage = scalesPageToFit;
    WKUserContentController *controller = self.wkWebView.configuration.userContentController;
    NSArray *scripts = [controller.userScripts copy];
    [controller removeAllUserScripts];
    for (WKUserScript *script in scripts) if (script != self.viewportScript) [controller addUserScript:script];
    [scripts release];
    self.viewportScript = nil;
    // Keep authored responsive viewports. Remove only a viewport we inserted.
    NSString *script = scalesPageToFit
        ? @"(function(){if(!document.querySelector('meta[name=viewport]')){var m=document.createElement('meta');m.name='viewport';m.content='width=device-width,initial-scale=1.0';m.setAttribute('data-cs-auto-viewport','1');(document.head||document.documentElement).appendChild(m);}})();"
        : @"(function(){var m=document.querySelector('meta[data-cs-auto-viewport]');if(m&&m.parentNode)m.parentNode.removeChild(m);})();";
    if (scalesPageToFit) {
        WKUserScript *viewport = [[WKUserScript alloc] initWithSource:script injectionTime:WKUserScriptInjectionTimeAtDocumentEnd forMainFrameOnly:YES];
        self.viewportScript = viewport;
        [viewport release];
        [controller addUserScript:self.viewportScript];
    }
    [self.wkWebView evaluateJavaScript:script completionHandler:nil];
}

- (void)webView:(WKWebView *)webView decidePolicyForNavigationAction:(WKNavigationAction *)action decisionHandler:(void (^)(WKNavigationActionPolicy))decisionHandler {
    NSURL *requestURL = action.request.URL;
    NSString *url = requestURL.absoluteString;
    if (requestURL.scheme.length && self.jsScheme.length && [requestURL.scheme caseInsensitiveCompare:self.jsScheme] == NSOrderedSame) {
        const auto callback = self.onJsCallback;
        decisionHandler(WKNavigationActionPolicyCancel);
        if (callback && url) callback([url UTF8String]);
        return;
    }
    const auto callback = self.shouldStartLoading;
    const bool allow = url && (!callback || callback([url UTF8String]));
    decisionHandler(allow ? WKNavigationActionPolicyAllow : WKNavigationActionPolicyCancel);
    (void)webView;
}

- (void)webView:(WKWebView *)webView didFinishNavigation:(WKNavigation *)navigation {
    const auto callback = self.didFinishLoading;
    NSString *url = webView.URL.absoluteString;
    if (callback && url) callback([url UTF8String]);
    (void)navigation;
}

- (void)notifyFailure:(WKWebView *)view error:(NSError *)error {
    const auto callback = self.didFailLoading;
    NSString *url = error.userInfo[NSURLErrorFailingURLStringErrorKey];
    id failingURL = error.userInfo[NSURLErrorFailingURLErrorKey];
    if (![url isKindOfClass:[NSString class]] && [failingURL isKindOfClass:[NSURL class]]) url = [failingURL absoluteString];
    if (![url isKindOfClass:[NSString class]]) url = view.URL.absoluteString;
    if (callback) callback(url ? [url UTF8String] : "");
}

- (void)webView:(WKWebView *)webView didFailProvisionalNavigation:(WKNavigation *)navigation withError:(NSError *)error {
    [self notifyFailure:webView error:error];
    (void)navigation;
}

- (void)webView:(WKWebView *)webView didFailNavigation:(WKNavigation *)navigation withError:(NSError *)error {
    [self notifyFailure:webView error:error];
    (void)navigation;
}

- (void)webViewWebContentProcessDidTerminate:(WKWebView *)webView {
    const auto callback = self.didFailLoading;
    NSString *url = webView.URL.absoluteString;
    if (callback) callback(url ? [url UTF8String] : "");
}

- (WKWebView *)webView:(WKWebView *)webView createWebViewWithConfiguration:(WKWebViewConfiguration *)configuration forNavigationAction:(WKNavigationAction *)action windowFeatures:(WKWindowFeatures *)windowFeatures {
    if (!action.targetFrame) [webView loadRequest:action.request];
    (void)configuration;
    (void)windowFeatures;
    return nil;
}

- (void)webView:(WKWebView *)webView runJavaScriptAlertPanelWithMessage:(NSString *)message initiatedByFrame:(WKFrameInfo *)frame completionHandler:(void (^)(void))completionHandler {
    UIViewController *presenter = webView.window.rootViewController;
    while (presenter.presentedViewController) presenter = presenter.presentedViewController;
    if (!presenter || presenter.isBeingDismissed) { completionHandler(); return; }
    UIAlertController *alert = [UIAlertController alertControllerWithTitle:message message:nil preferredStyle:UIAlertControllerStyleAlert];
    [alert addAction:[UIAlertAction actionWithTitle:NSLocalizedString(@"OK", nil) style:UIAlertActionStyleDefault handler:^(UIAlertAction *action) { completionHandler(); (void)action; }]];
    [presenter presentViewController:alert animated:YES completion:nil];
    (void)frame;
}

@end

// CS_WK_WEBVIEW_WRAPPER_END
