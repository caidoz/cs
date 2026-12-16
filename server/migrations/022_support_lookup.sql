-- CS lookup audit trail: who asked about which account, when. Server-only, no personal data.
-- No foreign key on purpose: the record outlives a deleted account.
CREATE TABLE IF NOT EXISTS support_lookup_log (
 seq BIGINT UNSIGNED NOT NULL AUTO_INCREMENT,
 looked_at DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP,
 user_id BIGINT UNSIGNED NOT NULL,
 found TINYINT NOT NULL DEFAULT 0,
 remote VARCHAR(64) NOT NULL DEFAULT '',
 PRIMARY KEY(seq),
 KEY ix_support_lookup_user(user_id,looked_at)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;
INSERT IGNORE INTO schema_version(version) VALUES(22);
