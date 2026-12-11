"""Compare authored HTML through Cloudflare's documented email obfuscation.

Decode only the email-protection markup and its injected decoder. Keep all other
markup and text so a stale policy or edited address still fails verification.
"""
import html,re
def email(encoded):
 raw=bytes.fromhex(encoded)
 if len(raw)<2:raise ValueError('Invalid protected email')
 return bytes(c^raw[0] for c in raw[1:]).decode('utf-8')
def canonical(body):
 text=body.decode('utf-8').replace('\r\n','\n')
 protected=r'<(a|span)\b(?=[^>]*\bclass="__cf_email__")(?=[^>]*\bdata-cfemail="([0-9a-fA-F]+)")[^>]*>.*?</\1>'
 text=re.sub(protected,lambda m:html.escape(email(m[2]),quote=False),text,flags=re.S)
 text=re.sub(r'href="/cdn-cgi/l/email-protection#([0-9a-fA-F]+)"',lambda m:'href="mailto:'+html.escape(email(m[1]),quote=True)+'"',text)
 text=re.sub(r'<script data-cfasync="false" src="/cdn-cgi/scripts/[0-9a-fA-F]+/cloudflare-static/email-decode\.min\.js"></script>','',text)
 return text.encode('utf-8')
