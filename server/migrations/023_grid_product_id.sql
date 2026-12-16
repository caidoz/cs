-- Play Console 에 진형 확장 상품이 ID `grid` 로 등록됐다(ID 는 나중에 바꿀 수 없다).
-- 옛 `grid_32` 행은 이미 기록된 구매 원장을 위해 남긴다.
INSERT INTO product (product_id,kind,memo) VALUES ('grid','noncon','grid')
ON DUPLICATE KEY UPDATE memo=VALUES(memo);
INSERT INTO product_grant (product_id,seq,grant_kind,grant_amount) VALUES ('grid',0,'grid32',1)
ON DUPLICATE KEY UPDATE grant_kind=VALUES(grant_kind),grant_amount=VALUES(grant_amount);
INSERT IGNORE INTO schema_version(version) VALUES(23);
