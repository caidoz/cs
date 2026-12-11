import unittest
from public_document_bytes import canonical
class PublicDocumentChecks(unittest.TestCase):
 def test_public_email_transform_preserves_the_authored_document(self):
  origin=b'<p>Contact a@b.test</p>\r\n</body>'
  public=b'<p>Contact <a href="/cdn-cgi/l/email-protection" class="__cf_email__" data-cfemail="006140622e74657374">[email&#160;protected]</a></p>\n<script data-cfasync="false" src="/cdn-cgi/scripts/5c5dd728/cloudflare-static/email-decode.min.js"></script></body>'
  self.assertEqual(canonical(origin),canonical(public))
 def test_mailto_link_and_nested_span_are_retained(self):
  origin=b'<a href="mailto:a@b.test">a@b.test</a>'
  public=b'<a href="/cdn-cgi/l/email-protection#006140622e74657374"><span class="__cf_email__" data-cfemail="006140622e74657374">[email&#160;protected]</span></a>'
  self.assertEqual(canonical(origin),canonical(public))
 def test_old_policy_is_still_rejected(self):
  self.assertNotEqual(canonical(b'<p>No profile photos</p>'),canonical(b'<p>Optional profile photos</p>'))
 def test_changed_contact_is_still_rejected(self):
  public=b'<span class="__cf_email__" data-cfemail="006140622e74657374">[email&#160;protected]</span>'
  self.assertNotEqual(canonical(b'c@d.test'),canonical(public))
 def test_other_scripts_and_markup_are_not_ignored(self):
  self.assertNotEqual(canonical(b'<p>hello</p>'),canonical(b'<p>hello</p><script src="other.js"></script>'))
if __name__=='__main__':unittest.main()
