#pragma once

#ifndef DRIVEROILCARDLISTDTO
#define DRIVEROILCARDLISTDTO
#include "../../GlobalInclude.h"


#include OATPP_CODEGEN_BEGIN(DTO)



/*司机油卡列表
* */
class DriverOilCardListDTO : public oatpp::DTO
{
	//初始化DTO
	DTO_INIT(DriverOilCardListDTO, DTO);
	//油卡ID，雪花算法ID为19位，超过 JS 安全整数范围，用字符串返回避免前端丢精度
	API_DTO_FIELD(String, oil_card_id, ZH_WORDS_GETTER("DRIVEROILCARDLIST.field.id"),false,"");
	//油卡卡号
	API_DTO_FIELD(String, oil_card_no, ZH_WORDS_GETTER("DRIVEROILCARDLIST.field.no"), false, "123456789");
	//油卡类型
	API_DTO_FIELD(Int32, oil_card_type, ZH_WORDS_GETTER("DRIVEROILCARDLIST.field.type"), false, 1);
	//油卡类型名称
	API_DTO_FIELD(String, oil_card_name, ZH_WORDS_GETTER("DRIVEROILCARDLIST.field.typeName"), false, ZH_WORDS_GETTER("DRIVEROILCARDLIST.cardtypename.name1"));
	//油卡余额
	API_DTO_FIELD(Float64, balance, ZH_WORDS_GETTER("DRIVEROILCARDLIST.field.balance"), false, 0.0);

};






#include OATPP_CODEGEN_END(DTO)
#endif // !_DRIVER_OIL_CARD_LIST_DTO_