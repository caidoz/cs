-- Request cooldown belongs to the account, including after guild disbanding.
CREATE TABLE IF NOT EXISTS social_help_clock (
 user_id BIGINT UNSIGNED NOT NULL PRIMARY KEY,
 last_at BIGINT NOT NULL DEFAULT 0,
 FOREIGN KEY(user_id) REFERENCES account(user_id) ON DELETE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;
INSERT INTO social_help_clock(user_id,last_at)
 SELECT user_id,MAX(created_at) FROM social_help_request GROUP BY user_id
 ON DUPLICATE KEY UPDATE last_at=GREATEST(social_help_clock.last_at,VALUES(last_at));
INSERT IGNORE INTO schema_version(version) VALUES(19);
