-- Future verified purchases only. Preserve balances, prior orders and entitlements.
START TRANSACTION;
UPDATE product_grant SET grant_amount=CASE product_id
 WHEN 'coin_01' THEN 110 WHEN 'coin_02' THEN 240 WHEN 'coin_03' THEN 750
 WHEN 'coin_04' THEN 3500 WHEN 'coin_05' THEN 10000 WHEN 'coin_06' THEN 25000 END
WHERE seq=0 AND grant_kind='coin'
 AND product_id IN ('coin_01','coin_02','coin_03','coin_04','coin_05','coin_06');
INSERT IGNORE INTO schema_version(version) VALUES(16);
COMMIT;
