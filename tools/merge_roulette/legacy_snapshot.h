#pragma once
// Construct legacy fixtures without pretending the current wire layout is old.
inline std::string legacySnapshotV13(const MergeRoulette::Run& run){
    std::istringstream input(run.encode());std::vector<std::string> fields;std::string field;
    while(input>>field)fields.push_back(field);
    if(MergeRoulette::SaveVersion>=23){for(size_t n=0;n<run.pendingRewards.size()+2;++n)fields.pop_back();}
    if(MergeRoulette::SaveVersion>=22)fields.pop_back(); // pending paid spin turn
    if(MergeRoulette::SaveVersion>=21){fields.pop_back();fields.pop_back();fields.pop_back();} // pending physical contacts
    if(MergeRoulette::SaveVersion>=19){fields.pop_back();fields.pop_back();fields.pop_back();} // empty reward presentation journal
    if(MergeRoulette::SaveVersion>=18){fields.pop_back();fields.pop_back();} // empty durable list and inactive field marker
    if(MergeRoulette::SaveVersion>=15)fields.pop_back(); // local energy was added after v14
    size_t cursor=2+15+3+2+MergeRoulette::Height;
    for(int list=0;list<2;++list){
        const int count=std::stoi(fields[cursor++]);
        for(int n=0;n<count;++n){cursor+=6;fields.erase(fields.begin()+cursor,fields.begin()+cursor+6);}
    }
    fields[1]="13";std::ostringstream out;
    for(size_t n=0;n<fields.size();++n){if(n)out<<' ';out<<fields[n];}
    return out.str();
}
