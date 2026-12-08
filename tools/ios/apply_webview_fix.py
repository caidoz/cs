"""Reapply the reviewed WKWebView backport to the separately supplied engine.

Edit patches/wkwebview_wrapper.inc, not the ignored engine copy. No downloads.
Unknown legacy engine revisions are refused instead of overwriting custom code.
"""
from pathlib import Path
import argparse,hashlib

ROOT=Path(__file__).resolve().parents[2]
SOURCE=ROOT/'cocos2d/cocos/ui/UIWebViewImpl-ios.mm'
TEMPLATE=Path(__file__).parent/'patches/wkwebview_wrapper.inc'
LEGACY_SHA256='e9d9f7190d7f01b9b8ac757e79d397906896f53f12d16699ffeb9e432eae6b7d'
BEGIN='// CS_WK_WEBVIEW_WRAPPER_BEGIN'
BASE='''// Relative data/HTML bases are bundle directories; explicit URLs retain their scheme.
static NSURL *WebViewBaseURL(const std::string& value) {
    NSString *text = [NSString stringWithUTF8String:value.c_str()];
    if (!text.length) return [NSBundle mainBundle].resourceURL;
    NSURL *url = [NSURL URLWithString:text];
    if (url.scheme.length) return url;
    NSString *path = text.isAbsolutePath ? text : [[NSBundle mainBundle].resourcePath stringByAppendingPathComponent:text];
    return [NSURL fileURLWithPath:path isDirectory:YES];
}

'''

def patch_text(text):
    owned=BEGIN in text or ('WebViewBaseURL' in text and 'data-cs-auto-viewport' in text)
    if not owned and hashlib.sha256(text.encode('utf8')).hexdigest()!=LEGACY_SHA256:
        raise ValueError('Unknown engine web-view revision; preserve it and review the backport before applying.')
    if 'static std::string getFixedBaseUrl(' in text:
        first=text.index('static std::string getFixedBaseUrl(')
        end=text.index('@interface UIWebViewWrapper :',first)
        text=text[:first]+BASE+text[end:]
    first=text.index(BEGIN) if BEGIN in text else text.index('@interface UIWebViewWrapper ()')
    end=text.index('namespace cocos2d {',first)
    text=text[:first]+TEMPLATE.read_text(encoding='utf8').rstrip()+'\n\n'+text[end:]
    if '#import <WebKit/WebKit.h>' not in text:
        anchor='#include "ui/UIWebViewImpl-ios.h"'
        if text.count(anchor)!=1:raise ValueError('Expected iOS implementation include is missing')
        text=text.replace(anchor,'#import <WebKit/WebKit.h>\n'+anchor)
    if '#import <UIKit/UIKit.h>' not in text:
        text=text.replace('#import <WebKit/WebKit.h>','#import <UIKit/UIKit.h>\n#import <WebKit/WebKit.h>',1)
    if '_uiWebViewWrapper.shouldStartLoading = nullptr;' not in text:
        anchor='WebViewImpl::~WebViewImpl(){\n'
        if text.count(anchor)!=1:raise ValueError('Expected WebViewImpl destructor is missing')
        text=text.replace(anchor,anchor+'''    _uiWebViewWrapper.shouldStartLoading = nullptr;
    _uiWebViewWrapper.didFinishLoading = nullptr;
    _uiWebViewWrapper.didFailLoading = nullptr;
    _uiWebViewWrapper.onJsCallback = nullptr;
''')
    return text

def prepare(write=False):
    old=SOURCE.read_text(encoding='utf8')
    new=patch_text(old)
    if new!=old:
        if not write:raise SystemExit('Engine web view needs preparation: python3 tools/ios/apply_webview_fix.py --write')
        SOURCE.write_text(new,encoding='utf8',newline='\n')
        print('Applied reviewed WKWebView backport; Apple SDK/device verification remains separate')
    else:print('PASS reviewed WKWebView engine backport is current')

if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--write',action='store_true');a=p.parse_args();prepare(a.write)
