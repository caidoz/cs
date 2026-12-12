-- Bounded reach masks, not click/event logs. Account deletion cascades.
CREATE TABLE IF NOT EXISTS funnel_account (
 user_id BIGINT UNSIGNED NOT NULL PRIMARY KEY,
 reached BIGINT UNSIGNED NOT NULL DEFAULT 0,
 enrolled_at DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP,
 next_upload_at DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP,
 KEY ix_funnel_enrolled(enrolled_at),
 FOREIGN KEY(user_id) REFERENCES account(user_id) ON DELETE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;
CREATE TABLE IF NOT EXISTS funnel_day (
 user_id BIGINT UNSIGNED NOT NULL,
 day DATE NOT NULL,
 reached BIGINT UNSIGNED NOT NULL DEFAULT 0,
 PRIMARY KEY(user_id,day),
 KEY ix_funnel_day(day),
 FOREIGN KEY(user_id) REFERENCES account(user_id) ON DELETE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;
INSERT IGNORE INTO schema_version(version) VALUES(21);
