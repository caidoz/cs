-- Server-only moderation and per-user blocks. Never accept these via save dumps.
CREATE TABLE IF NOT EXISTS player_block (
 user_id BIGINT UNSIGNED NOT NULL,
 target_id BIGINT UNSIGNED NOT NULL,
 created_at DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP,
 PRIMARY KEY(user_id,target_id),
 FOREIGN KEY(user_id) REFERENCES account(user_id) ON DELETE CASCADE,
 FOREIGN KEY(target_id) REFERENCES account(user_id) ON DELETE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;
CREATE TABLE IF NOT EXISTS player_report (
 user_id BIGINT UNSIGNED NOT NULL,
 target_id BIGINT UNSIGNED NOT NULL,
 reason VARCHAR(32) NOT NULL,
 reported_name VARCHAR(64) NOT NULL,
 status VARCHAR(16) NOT NULL DEFAULT 'open',
 created_at DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP,
 PRIMARY KEY(user_id,target_id,reason),
 KEY moderation_queue(status,created_at),
 FOREIGN KEY(user_id) REFERENCES account(user_id) ON DELETE CASCADE,
 FOREIGN KEY(target_id) REFERENCES account(user_id) ON DELETE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;
INSERT IGNORE INTO schema_version(version) VALUES(17);
