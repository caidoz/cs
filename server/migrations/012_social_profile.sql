-- 소셜 로그인 프로필(표시 이름). 구글의 name 청구만 저장한다. 이메일·사진 주소는 저장하지 않는다.
-- 서버만 쓰는 표(dump.go serverOnlyTables)라 유저 덤프에 들어가지 않는다.
-- 되돌리려면 account_profile 과 social_auth_flow.profile_name 을 지우고 schema_version 에서 12 를 빼면 된다.
CREATE TABLE IF NOT EXISTS account_profile (
 user_id BIGINT UNSIGNED NOT NULL,
 provider TINYINT UNSIGNED NOT NULL,
 display_name VARCHAR(100) NOT NULL DEFAULT '',
 updated_at DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
 PRIMARY KEY(user_id,provider),
 CONSTRAINT fk_profile_account FOREIGN KEY(user_id) REFERENCES account(user_id) ON DELETE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;
ALTER TABLE social_auth_flow ADD COLUMN IF NOT EXISTS profile_name VARCHAR(100) NOT NULL DEFAULT '';
INSERT IGNORE INTO schema_version(version) VALUES(12);
