-- Verified provider pictures are server-owned; missing pictures use client defaults.
ALTER TABLE account_profile ADD COLUMN IF NOT EXISTS picture_url VARCHAR(2048) NOT NULL DEFAULT '';
ALTER TABLE social_auth_flow ADD COLUMN IF NOT EXISTS profile_picture VARCHAR(2048) NOT NULL DEFAULT '';
INSERT IGNORE INTO schema_version(version) VALUES(20);
