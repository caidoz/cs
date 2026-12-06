-- Display-name reservations are independent of wallet/save revisions.
CREATE TABLE IF NOT EXISTS account_nickname (
 user_id BIGINT UNSIGNED NOT NULL,
 name VARCHAR(24) NOT NULL,
 name_key VARBINARY(192) NOT NULL,
 PRIMARY KEY(user_id),
 UNIQUE KEY unique_nickname(name_key),
 FOREIGN KEY(user_id) REFERENCES account(user_id) ON DELETE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;
INSERT IGNORE INTO schema_version(version) VALUES(13);
