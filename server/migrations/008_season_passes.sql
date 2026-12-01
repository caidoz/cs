-- Each entitlement stores the purchased 30-day season ID, never a client flag.
ALTER TABLE player
 MODIFY COLUMN own_adventure INT NOT NULL DEFAULT 0,
 MODIFY COLUMN own_collection INT NOT NULL DEFAULT 0,
 MODIFY COLUMN own_boss INT NOT NULL DEFAULT 0;
SET @pass_season=GREATEST(1,FLOOR((UNIX_TIMESTAMP()-946652400-9831*86400)/(30*86400))+1);
UPDATE player SET
 own_adventure=IF(own_adventure>0,@pass_season,0),
 own_collection=IF(own_collection>0,@pass_season,0),
 own_boss=IF(own_boss>0,@pass_season,0);
UPDATE product SET kind='consumable' WHERE product_id IN ('pass_adventure','pass_collection','pass_boss');
INSERT INTO schema_version(version) VALUES(8);
