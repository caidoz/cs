#include "FeatureAvailability.h"
namespace FeatureAvailability {
bool acceptStatus(const std::string& text){
    rapidjson::Document root;
    if(root.Parse(text.c_str()).HasParseError()||!root.IsObject()||!root.HasMember("features")||!root["features"].IsObject()){close();return false;}
    const auto& config=root["features"];
    if(!config.HasMember("schema")||!config["schema"].IsInt()||config["schema"].GetInt()!=1){close();return false;}
    State next;next.received=clock();next.products=state().products;
    for(const char* key:{"pvp","castle_shooter","social_friends"}){
        if(!config.HasMember(key)||!config[key].IsBool()){close();return false;}
        if(config[key].GetBool())next.enabled|=feature(key);
    }
    if(!config.HasMember("product_features")||!config["product_features"].IsObject()||config["product_features"].MemberCount()>128){close();return false;}
    for(auto it=config["product_features"].MemberBegin();it!=config["product_features"].MemberEnd();++it){
        if(!it->name.IsString()||!it->name.GetStringLength()||it->name.GetStringLength()>96||!it->value.IsArray()||it->value.Empty()||it->value.Size()>3){close();return false;}
        unsigned required=0;
        for(const auto& key:it->value.GetArray()){
            const unsigned bit=key.IsString()?feature(key.GetString()):0;
            if(!bit){close();return false;}required|=bit;
        }
        next.products[it->name.GetString()]=required;
    }
    state()=next;return true;
}
}
