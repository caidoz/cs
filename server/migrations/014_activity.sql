-- Daily activity: one row per account per KST day. Source for DAU and retention.
-- Server-only (not part of the save dump). Additive.
CREATE TABLE IF NOT EXISTS account_activity (
 user_id BIGINT UNSIGNED NOT NULL,
 day DATE NOT NULL,
 PRIMARY KEY(user_id,day),
 KEY idx_activity_day(day),
 FOREIGN KEY(user_id) REFERENCES account(user_id) ON DELETE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;
-- Backfill: the creation day and the last login day are the only days we know.
-- Day = KST, independent of the DB session time zone.
INSERT IGNORE INTO account_activity(user_id,day)
 SELECT user_id, DATE(DATE_ADD(created_at, INTERVAL (32400 - TIMESTAMPDIFF(SECOND, UTC_TIMESTAMP(), NOW())) SECOND)) FROM account;
INSERT IGNORE INTO account_activity(user_id,day)
 SELECT user_id, DATE(DATE_ADD(last_login_at, INTERVAL (32400 - TIMESTAMPDIFF(SECOND, UTC_TIMESTAMP(), NOW())) SECOND)) FROM account WHERE last_login_at IS NOT NULL;
INSERT IGNORE INTO schema_version(version) VALUES(14);
