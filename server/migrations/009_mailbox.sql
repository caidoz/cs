-- Authoritative delivery/claim ledger. Never included in client save dumps.
CREATE TABLE IF NOT EXISTS mail_campaign (
 campaign_key VARCHAR(96) NOT NULL PRIMARY KEY,
 title VARCHAR(160) NOT NULL,
 body TEXT NOT NULL,
 sender VARCHAR(80) NOT NULL,
 rewards TEXT NOT NULL,
 issued_at BIGINT NOT NULL,
 expires_at BIGINT NOT NULL,
 request_hash CHAR(64) NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;
CREATE TABLE IF NOT EXISTS mailbox (
 user_id BIGINT UNSIGNED NOT NULL,
 campaign_key VARCHAR(96) NOT NULL,
 read_at BIGINT NOT NULL DEFAULT 0,
 claimed_at BIGINT NOT NULL DEFAULT 0,
 PRIMARY KEY(user_id,campaign_key),
 CONSTRAINT fk_mail_player FOREIGN KEY(user_id) REFERENCES player(user_id) ON DELETE CASCADE,
 CONSTRAINT fk_mail_campaign FOREIGN KEY(campaign_key) REFERENCES mail_campaign(campaign_key)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;
CREATE TABLE IF NOT EXISTS service_maintenance (
 singleton TINYINT NOT NULL PRIMARY KEY,
 title VARCHAR(160) NOT NULL,
 message TEXT NOT NULL,
 starts_at BIGINT NOT NULL,
 ends_at BIGINT NOT NULL,
 enabled BOOLEAN NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;
INSERT IGNORE INTO schema_version(version) VALUES(9);
