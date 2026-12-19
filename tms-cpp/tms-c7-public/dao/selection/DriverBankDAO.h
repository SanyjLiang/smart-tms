#pragma once
#ifndef _DRIVER_BANK_DAO_
#define _DRIVER_BANK_DAO_

#include "BaseDAO.h"
#include "domain/do/selection/DriverBankDO.h"
#include "domain/query/selection/DriverBankNameQuery.h"


class DriverBankDAO : public BaseDAO
{
public:
	
	std::list<PtrDriverBankDO> selectByNameList(const DriverBankNameQuery::Wrapper& query);
};

#endif 
