-- Permanent progression entitlements; never rewrite balances or prior purchase journals.
ALTER TABLE player
 ADD COLUMN own_adventure TINYINT NOT NULL DEFAULT 0,
 ADD COLUMN own_collection TINYINT NOT NULL DEFAULT 0,
 ADD COLUMN own_boss TINYINT NOT NULL DEFAULT 0,
 ADD COLUMN own_robin TINYINT NOT NULL DEFAULT 0,
 ADD COLUMN own_diana TINYINT NOT NULL DEFAULT 0,
 ADD COLUMN own_maxx TINYINT NOT NULL DEFAULT 0,
 ADD COLUMN own_grid32 TINYINT NOT NULL DEFAULT 0;
INSERT INTO product (product_id,kind,memo) VALUES
 ('pass_adventure','noncon','pass_adventure'),
 ('pass_collection','noncon','pass_collection'),
 ('pass_boss','noncon','pass_boss'),
 ('growth_robin','noncon','growth_robin'),
 ('growth_diana','noncon','growth_diana'),
 ('growth_maxx','noncon','growth_maxx'),
 ('grid_32','noncon','grid_32');
INSERT INTO product_grant (product_id,seq,grant_kind,grant_amount) VALUES
 ('pass_adventure',0,'adventure',1),
 ('pass_collection',0,'collection',1),
 ('pass_boss',0,'boss',1),
 ('growth_robin',0,'robin',1),
 ('growth_diana',0,'diana',1),
 ('growth_maxx',0,'maxx',1),
 ('grid_32',0,'grid32',1);
UPDATE product_grant SET grant_amount=CASE product_id WHEN 'coin_01' THEN 110 WHEN 'coin_02' THEN 220 WHEN 'coin_03' THEN 600 WHEN 'coin_04' THEN 2500 WHEN 'coin_05' THEN 6500 WHEN 'coin_06' THEN 14000 END WHERE grant_kind='coin' AND product_id IN ('coin_01','coin_02','coin_03','coin_04','coin_05','coin_06');
INSERT INTO schema_version (version) VALUES (7);
