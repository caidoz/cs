-- Server-owned expedition decisions and atomic economic receipts.
CREATE TABLE IF NOT EXISTS siege_encounter (
 user_id BIGINT UNSIGNED NOT NULL,
 request_id CHAR(32) CHARACTER SET ascii NOT NULL,
 decision VARCHAR(16) CHARACTER SET ascii NOT NULL,
 battle_id CHAR(32) CHARACTER SET ascii NOT NULL DEFAULT '',
 created_at BIGINT NOT NULL,
 PRIMARY KEY(user_id,request_id), KEY idx_siege_encounter_time(user_id,created_at),
 FOREIGN KEY(user_id) REFERENCES player(user_id) ON DELETE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;
CREATE TABLE IF NOT EXISTS siege_economy (
 user_id BIGINT UNSIGNED NOT NULL PRIMARY KEY,
 day_key BIGINT NOT NULL DEFAULT 0,
 attacks_received INT NOT NULL DEFAULT 0,
 losses_received INT NOT NULL DEFAULT 0,
 shields INT NOT NULL DEFAULT 0,
 shield_day BIGINT NOT NULL DEFAULT 0,
 protected_until BIGINT NOT NULL DEFAULT 0,
 FOREIGN KEY(user_id) REFERENCES player(user_id) ON DELETE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;
CREATE TABLE IF NOT EXISTS siege_settlement (
 battle_id CHAR(32) CHARACTER SET ascii NOT NULL PRIMARY KEY,
 user_id BIGINT UNSIGNED NOT NULL,
 opponent_id BIGINT UNSIGNED NOT NULL,
 fee BIGINT NOT NULL,
 quoted_loot BIGINT NOT NULL,
 paid_loot BIGINT NOT NULL DEFAULT 0,
 shielded TINYINT NOT NULL DEFAULT 0,
 settled TINYINT NOT NULL DEFAULT 0,
 damage_choices VARCHAR(100) NOT NULL DEFAULT '[]',
 damaged_part INT NOT NULL DEFAULT -1,
 FOREIGN KEY(battle_id) REFERENCES async_siege_battle(battle_id) ON DELETE CASCADE,
 KEY idx_siege_settlement_pair(user_id,opponent_id)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;
INSERT IGNORE INTO schema_version(version) VALUES(25);
