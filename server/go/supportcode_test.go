package main

import "testing"

// Classes/SupportCode.h 와 tools/support/test_support_code.cpp 가 같은 값을 쓴다.
var supportVectors = map[int64]string{
	1:         "CS-0000-0017",
	987654321: "CS-0XDW-T5H8",
}

func TestSupportCodeRoundTrip(t *testing.T) {
	for _, id := range []int64{1, 2, 31, 32, 1000, 987654321, 1 << 40} {
		code := supportCodeEncode(id)
		got, ok := supportCodeDecode(code)
		if !ok || got != id {
			t.Fatalf("id %d code %q decoded %d %v", id, code, got, ok)
		}
	}
	if got, ok := supportCodeDecode(" cs-0000-oo17 "); !ok || got != 1 {
		t.Fatal("lowercase/O confusion not accepted", got, ok)
	}
}

func TestSupportCodeRejectsTypos(t *testing.T) {
	code := supportCodeEncode(987654321)
	b := []byte(code)
	for i := range b {
		if b[i] == '-' || i < 2 {
			continue
		}
		c := b[i]
		for _, r := range []byte(supportAlphabet) {
			if r == c {
				continue
			}
			b[i] = r
			if id, ok := supportCodeDecode(string(b)); ok && id == 987654321 {
				t.Fatalf("typo at %d accepted: %s", i, b)
			}
		}
		b[i] = c
	}
	if _, ok := supportCodeDecode("CS-1234"); ok {
		t.Fatal("short code accepted")
	}
	if supportCodeEncode(0) != "" || supportCodeEncode(-5) != "" {
		t.Fatal("non-positive id encoded")
	}
}

func TestSupportCodeVectors(t *testing.T) {
	for id, want := range supportVectors {
		if got := supportCodeEncode(id); got != want {
			t.Fatalf("%d -> %s, want %s", id, got, want)
		}
	}
}
