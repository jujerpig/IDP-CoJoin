#pragma once
#include"engine.h"
#include"../../Common/include/Defines.h"
#include"../../Crypto/include/ECC_field.h"
#include"../../Crypto/include/ECC_point.h"
#include"ByteChannel.h"
#include"ByteStream.h"
namespace CoJoin
{
    #ifndef MSG
    #define MSG
    struct msg{
    msg(ECC_field* field, size_t num_feats): enc_query_id({EC_point(field),EC_point(field)}){
        enc_query_id.first.SetInfinity();
        enc_query_id.second.SetInfinity();
        enc_query_shares.reserve(num_feats);
        for(int i = 0; i< num_feats; ++i){
            enc_query_shares.push_back({BInt(1),BInt(1)});
        }
    }
    std::pair<EC_point, EC_point> enc_query_id;
    std::vector<std::pair<BInt, BInt>> enc_query_shares;
   };
   #endif
   
    inline std::vector<u8> export_msg_to_bytes(msg& m){
        auto point_byte_len = m.enc_query_id.first.GetField()->GetExportByteLen();
        auto enc_id_byte_len = point_byte_len * 2;
        auto enc_feat_byte_len = m.enc_query_shares.size() * 2 * PAILLIER_FE_BYTE_LEN;
        std::vector<u8> buf(enc_id_byte_len + enc_feat_byte_len + 4, 0);
        ByteStream bs(buf.data(), buf.size());
        bs.WritePoint(m.enc_query_id.first);
        //std::cout<<"client msg: c1: ";
        //m.enc_query_id.first.PrintPoint();
        bs.WritePoint(m.enc_query_id.second);
        //std::cout<<"client msg: c2: ";
       // m.enc_query_id.second.PrintPoint();
        bs.WriteU32(m.enc_query_shares.size());
        for( int i = 0; i < m.enc_query_shares.size(); ++i){
            auto &p = m.enc_query_shares[i];
            bs.WritePaiCyp(p.first);
            bs.WritePaiCyp(p.second);
        }
        return buf;
    }
    
    inline void send_u32(EndPoint &A,  const u32& val){
        std::vector<u8> buf(4,0);
        std::memcpy(buf.data(), &val, 4);
        A.Send(buf);
    }

    inline void send_msg(EndPoint &A, msg &m){
        auto buf = export_msg_to_bytes(m);
        A.Send(buf);
    }

    inline u32 BInt2U32(const BInt& num){
        auto buf = num.export_to_bytes();
        u32 res;
        std::memcpy(&res, buf.data(), 4);
        return res;
    }

} // namespace CoJoin
