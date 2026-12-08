"""Reviewable patch for the ignored vendored Cocos transport. No network access."""
from pathlib import Path
import argparse
root=Path(__file__).resolve().parents[2]
path=root/'cocos2d/cocos/network/HttpAsynConnection-apple.m'
METHOD='''- (BOOL) shouldTrustProtectionSpace:(NSURLProtectionSpace*)protectionSpace
{
    SecTrustRef trust = protectionSpace.serverTrust;
    if (trust == NULL || protectionSpace.host.length == 0) return NO;
    // Validate both the system trust chain and the requested hostname.
    SecPolicyRef policy = SecPolicyCreateSSL(true, (CFStringRef)protectionSpace.host);
    OSStatus policyStatus = SecTrustSetPolicies(trust, policy);
    CFRelease(policy);
    if (policyStatus != errSecSuccess) return NO;
    if (sslFile != nil) {
        NSString *path = [[NSBundle mainBundle] pathForResource:sslFile ofType:@"der"];
        NSData *data = path ? [NSData dataWithContentsOfFile:path] : nil;
        if (!data) return NO;
        SecCertificateRef certificate = SecCertificateCreateWithData(NULL, (CFDataRef)data);
        if (!certificate) return NO;
        const void *values[] = { certificate };
        CFArrayRef anchors = CFArrayCreate(NULL, values, 1, &kCFTypeArrayCallBacks);
        OSStatus status = SecTrustSetAnchorCertificates(trust, anchors);
        CFRelease(anchors); CFRelease(certificate);
        if (status != errSecSuccess) return NO;
    }
    // A missing pin means system trust, never trust-all. Never install exceptions.
    if (@available(iOS 12.0, macOS 10.14, *)) return SecTrustEvaluateWithError(trust, NULL);
    SecTrustResultType result = kSecTrustResultInvalid;
    return SecTrustEvaluate(trust, &result) == errSecSuccess &&
        (result == kSecTrustResultUnspecified || result == kSecTrustResultProceed);
}

'''
def verify(text):
 return 'SecPolicyCreateSSL(true' in text and 'SecTrustEvaluateWithError' in text and 'SecTrustSetExceptions' not in text and 'performDefaultHandlingForAuthenticationChallenge' in text
def main():
 p=argparse.ArgumentParser();p.add_argument('--check',action='store_true');a=p.parse_args();text=path.read_text(encoding='utf-8')
 if verify(text):print('PASS Apple transport system trust + hostname validation, no trust exceptions');return
 if a.check:raise SystemExit('Unsafe vendored Apple transport: run python tools/store/apply_apple_tls_fix.py before building.')
 start=text.index('- (BOOL) shouldTrustProtectionSpace:');end=text.index('- (void) connection:',start)
 assert 'return YES;' in text[start:end],'Unknown custom transport: review it manually'
 text=text[:start]+METHOD+text[end:]
 marker='    //Should server trust client?';assert marker in text
 text=text.replace(marker,'''    if (![protectionSpace.authenticationMethod isEqualToString:NSURLAuthenticationMethodServerTrust]) {
        [sender performDefaultHandlingForAuthenticationChallenge:challenge];
        return;
    }
    // Authenticate the server before releasing any account or purchase request.''',1)
 assert verify(text);path.write_text(text,encoding='utf-8');print('Applied Apple transport validation patch.')
if __name__=='__main__':main()
