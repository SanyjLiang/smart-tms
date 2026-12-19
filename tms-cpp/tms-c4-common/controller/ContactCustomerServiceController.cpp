#include "stdafx.h"
#include "ContactCustomerServiceController.h"
#include "service/shiyue/ContactCustomerServiceService.h"

ContactCustomerServiceJsonVO::Wrapper
ContactCustomerServiceController::executeQueryCustomerService()
{
    auto vo = ContactCustomerServiceJsonVO::createShared();
    auto data = ContactCustomerServiceService().getInfo();
    if (!data)
    {
        vo->init(nullptr, RS_SERVER_ERROR);
        return vo;
    }

    std::string error = data->validate();
    if (!error.empty())
    {
        vo->init(nullptr, RS_SERVER_ERROR);
        return vo;
    }

    vo->success(data);
    return vo;
}
