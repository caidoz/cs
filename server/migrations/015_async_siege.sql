-- Server-only feature tables; client dumps with inventory schema 11 remain compatible.
CREATE TABLE IF NOT EXISTS async_siege_defense (
 user_id BIGINT UNSIGNED NOT NULL PRIMARY KEY,
 version INT UNSIGNED NOT NULL DEFAULT 1,
 castle SMALLINT UNSIGNED NOT NULL,
 grid_cells TINYINT UNSIGNED NOT NULL,
 snapshot MEDIUMTEXT NOT NULL,
 updated_at BIGINT NOT NULL,
 CONSTRAINT fk_async_defense_player FOREIGN KEY(user_id) REFERENCES player(user_id) ON DELETE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;
CREATE TABLE IF NOT EXISTS async_siege_battle (
 battle_id CHAR(32) CHARACTER SET ascii NOT NULL PRIMARY KEY,
 user_id BIGINT UNSIGNED NOT NULL,
 opponent_id BIGINT UNSIGNED NOT NULL,
 defense_version INT UNSIGNED NOT NULL,
 snapshot MEDIUMTEXT NOT NULL,
 started_at BIGINT NOT NULL,
 finished_at BIGINT NOT NULL DEFAULT 0,
 result VARCHAR(12) CHARACTER SET ascii NOT NULL DEFAULT 'open',
 active_player BIGINT UNSIGNED AS (IF(result='open',user_id,NULL)) STORED,
 UNIQUE KEY uq_async_active_player(active_player),
 KEY idx_async_battle_owner(user_id,started_at),
 CONSTRAINT fk_async_battle_player FOREIGN KEY(user_id) REFERENCES player(user_id) ON DELETE CASCADE,
 CONSTRAINT fk_async_battle_opponent FOREIGN KEY(opponent_id) REFERENCES player(user_id) ON DELETE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;
INSERT IGNORE INTO schema_version(version) VALUES(15);
