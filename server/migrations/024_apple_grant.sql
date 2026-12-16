-- Sign in with Apple refresh token. 서버만 읽는 표라 유저 덤프에 넣지 않는다.
-- 계정 삭제 때 Apple 에 회수(revoke)하려고 보관하고, 회수한 뒤 지운다.
-- Apple 계정 번호(sub)가 키라 게임 계정 FK 는 없다.
CREATE TABLE IF NOT EXISTS apple_grant (
 provider_uid VARCHAR(255) NOT NULL PRIMARY KEY,
 refresh_token VARCHAR(1024) NOT NULL,
 updated_at DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;
INSERT IGNORE INTO schema_version(version) VALUES(24);
