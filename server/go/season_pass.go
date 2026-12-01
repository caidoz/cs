package main

import (
	"context"
	"database/sql"
	"errors"
	"fmt"
)

const passSeasonStart int64 = 9831 * 86400 // 2026-12-01 00:00 KST, relative to GameEpoch.
const passSeasonDuration int64 = 30 * 86400

var errSeasonPassOwned = errors.New("season pass already owned")
var seasonPassColumns = map[string]string{"adventure": "own_adventure", "collection": "own_collection", "boss": "own_boss"}

func passSeasonID(now int64) int64 {
	if now < passSeasonStart {
		return 0
	}
	return (now-passSeasonStart)/passSeasonDuration + 1
}

func grantSeasonPass(ctx context.Context, tx *sql.Tx, userID int64, column string) error {
	season := passSeasonID(gameNow())
	if season == 0 {
		return fmt.Errorf("pass season has not started")
	}
	var owned int64
	// The player-row lock serializes different orders for the same season as well
	// as the existing unique order ID protection against receipt replays.
	if err := tx.QueryRowContext(ctx, fmt.Sprintf("SELECT %s FROM player WHERE user_id = ? FOR UPDATE", column), userID).Scan(&owned); err != nil {
		return err
	}
	if owned >= season {
		return errSeasonPassOwned
	}
	_, err := tx.ExecContext(ctx, fmt.Sprintf("UPDATE player SET %s = ? WHERE user_id = ?", column), season, userID)
	return err
}
