#pragma once
/* ... 版权头 ... */
#ifndef _WAYBILL_DAO_
#define _WAYBILL_DAO_
#include "BaseDAO.h"
#include "../../../domain/do/Celine/WaybillDO.h"

class WaybillDAO : public BaseDAO
{
public:
	int updateSealNumber(long long waybillId, const std::string& leadSealNumber);
	bool existsById(long long waybillId);
};
#endif // !_WAYBILL_DAO_