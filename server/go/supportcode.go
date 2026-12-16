package main

import "strings"

// 고객센터 문의 코드. 클라이언트 Classes/SupportCode.h 와 같은 규칙이다.
// CS-0000-1Z4M 꼴(Crockford base32, 끝 한 글자는 검사 문자)에서 user_id 를 되돌린다.
const supportAlphabet = "0123456789ABCDEFGHJKMNPQRSTVWXYZ"

func supportCheck(digits string) int {
	sum := 0
	for i := 0; i < len(digits); i++ {
		sum += strings.IndexByte(supportAlphabet, digits[i]) * (i + 1)
	}
	return sum % 32
}

func supportCodeEncode(id int64) string {
	if id <= 0 {
		return ""
	}
	digits := ""
	for v := id; v > 0; v /= 32 {
		digits = string(supportAlphabet[v%32]) + digits
	}
	for len(digits) < 7 {
		digits = "0" + digits
	}
	digits += string(supportAlphabet[supportCheck(digits)])
	out := "CS"
	for i := 0; i < len(digits); i++ {
		if i%4 == 0 {
			out += "-"
		}
		out += string(digits[i])
	}
	return out
}

// 틀린 코드는 0, false.
func supportCodeDecode(text string) (int64, bool) {
	t := strings.ToUpper(strings.TrimSpace(text))
	t = strings.TrimPrefix(t, "CS")
	var digits []byte
	for i := 0; i < len(t); i++ {
		c := t[i]
		if c == '-' || c == ' ' {
			continue
		}
		switch c {
		case 'O':
			c = '0'
		case 'I', 'L':
			c = '1'
		}
		if strings.IndexByte(supportAlphabet, c) < 0 {
			return 0, false
		}
		digits = append(digits, c)
	}
	if len(digits) < 3 || len(digits) > 14 {
		return 0, false
	}
	body := string(digits[:len(digits)-1])
	if supportAlphabet[supportCheck(body)] != digits[len(digits)-1] {
		return 0, false
	}
	var id int64
	for i := 0; i < len(body); i++ {
		id = id*32 + int64(strings.IndexByte(supportAlphabet, body[i]))
	}
	return id, id > 0
}
