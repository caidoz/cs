CREATE TABLE IF NOT EXISTS social_auth_flow (
 flow_id CHAR(64) NOT NULL PRIMARY KEY,
 poll_hash CHAR(64) NOT NULL,
 ticket_hash CHAR(64) NOT NULL DEFAULT '',
 provider TINYINT NOT NULL,
 intent VARCHAR(8) NOT NULL,
 owner_id BIGINT UNSIGNED NOT NULL DEFAULT 0,
 result_id BIGINT UNSIGNED NOT NULL DEFAULT 0,
 provider_uid VARCHAR(255) NOT NULL DEFAULT '',
 nonce CHAR(64) NOT NULL,
 verifier CHAR(64) NOT NULL,
 return_uri VARCHAR(200) NOT NULL,
 status VARCHAR(16) NOT NULL DEFAULT 'pending',
 error_code VARCHAR(32) NOT NULL DEFAULT '',
 expires_at BIGINT NOT NULL,
 KEY idx_social_expiry(expires_at)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;
INSERT IGNORE INTO schema_version(version) VALUES(10);
