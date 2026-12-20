package main

// This reports configuration, not proof that a particular receipt is valid.
// Every actual receipt still uses the production verifier inside Grant.
func (s *server) billingCapabilities() map[string]bool {
	p, ok := s.verifier.(platformVerifier)
	return map[string]bool{"android": ok && p.android != nil, "ios": ok && p.ios != nil, "onestore": false}
}
