-- Preserve every existing quantity, option, socket and global item UID.
-- Retire the old one-row-per-kind constraint; equipment is instance-owned.
ALTER TABLE inventory ADD COLUMN IF NOT EXISTS source_slot BIGINT UNSIGNED NULL;
UPDATE inventory SET source_slot=item_uid WHERE source_slot IS NULL;
ALTER TABLE inventory MODIFY COLUMN source_slot BIGINT UNSIGNED NOT NULL;
ALTER TABLE inventory ADD KEY IF NOT EXISTS idx_inventory_kind(user_id,item_type,detail,grade);
ALTER TABLE inventory DROP INDEX IF EXISTS uq_inventory;
ALTER TABLE inventory ADD UNIQUE KEY IF NOT EXISTS uq_inventory_source(user_id,source_slot);
INSERT IGNORE INTO schema_version(version) VALUES(11);
