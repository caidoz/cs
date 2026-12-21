package main

import (
	"bytes"
	"encoding/json"
	"errors"
	"io"
	"net/http"
	"os"
)

var errFeatureClosed = errors.New("feature_closed")

// Read on every status/action request: atomic file replacement takes effect
// without restarting the server. Absent/invalid configuration closes all modes.
type FeatureConfig struct {
	Schema          int                 `json:"schema"`
	PVP             bool                `json:"pvp"`
	CastleShooter   bool                `json:"castle_shooter"`
	SocialFriends   bool                `json:"social_friends"`
	ProductFeatures map[string][]string `json:"product_features"`
}

func closedFeatures() FeatureConfig {
	return FeatureConfig{Schema: 1, ProductFeatures: map[string][]string{}}
}

func parseFeatures(data []byte) (FeatureConfig, bool) {
	var wire struct {
		Schema        int                 `json:"schema"`
		PVP           *bool               `json:"pvp"`
		CastleShooter *bool               `json:"castle_shooter"`
		SocialFriends *bool               `json:"social_friends"`
		Products      map[string][]string `json:"product_features"`
	}
	d := json.NewDecoder(bytes.NewReader(data))
	d.DisallowUnknownFields()
	if len(data) > 64*1024 || d.Decode(&wire) != nil || d.Decode(new(interface{})) != io.EOF || wire.Schema != 1 || wire.PVP == nil || wire.CastleShooter == nil || wire.SocialFriends == nil || wire.Products == nil || len(wire.Products) > 128 {
		return closedFeatures(), false
	}
	for id, keys := range wire.Products {
		if len(id) == 0 || len(id) > 96 || len(keys) == 0 || len(keys) > 3 {
			return closedFeatures(), false
		}
		for _, key := range keys {
			if key != "pvp" && key != "castle_shooter" && key != "social_friends" {
				return closedFeatures(), false
			}
		}
	}
	return FeatureConfig{wire.Schema, *wire.PVP, *wire.CastleShooter, *wire.SocialFriends, wire.Products}, true
}

func releaseFeatures() FeatureConfig {
	path := os.Getenv("INSAM_FEATURES_FILE")
	if path == "" {
		path = "features.json"
	}
	f, err := os.Open(path)
	if err != nil {
		return closedFeatures()
	}
	defer f.Close()
	data, err := io.ReadAll(io.LimitReader(f, 64*1024+1))
	if err != nil {
		return closedFeatures()
	}
	config, ok := parseFeatures(data)
	if !ok {
		return closedFeatures()
	}
	return config
}

func featureClosed(w http.ResponseWriter, feature string) {
	jsonReply(w, http.StatusForbidden, map[string]interface{}{"error": "feature_closed", "feature": feature, "features": releaseFeatures()})
}

func (f FeatureConfig) allowSiegeAction(action string) bool {
	if f.PVP {
		return true
	}
	switch action {
	case "finish", "damage", "withdraw", "block", "unblock", "report", "blocked":
		return true
	}
	return false
}

func (f FeatureConfig) productVisible(id string) bool {
	for _, key := range f.ProductFeatures[id] {
		if (key == "pvp" && !f.PVP) || (key == "castle_shooter" && !f.CastleShooter) || (key == "social_friends" && !f.SocialFriends) {
			return false
		}
	}
	return true
}
