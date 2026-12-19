#ifndef _WAYBILL_VOUCHER_SERVICE_H_
#define _WAYBILL_VOUCHER_SERVICE_H_

#include "../../domain/do/feng/WaybillVoucherLoadDO.h"
#include "../../dao/feng/WaybillVoucherDAO.h"
#include "../../domain/dto/CommonDTO.h"
#include "../../domain/vo/CommonVO.h"
#include "../../../tms-c4-common/Macros.h"
#include <list>
#include <oatpp/core/Types.hpp>

class WaybillVoucherService {
public:
	oatpp::List<LoadingListVO::Wrapper> getListByWaybillId(oatpp::Int64 waybillId);

	LoadingVO::Wrapper getByWaybillId(oatpp::Int64 waybillId);

	bool saveData(const ADD_loadingDTO::Wrapper& dto);
private:
	static int64_t countAttachmentNum(const std::string& attachStr);
};

#endif // _WAYBILL_VOUCHER_SERVICE_H_
