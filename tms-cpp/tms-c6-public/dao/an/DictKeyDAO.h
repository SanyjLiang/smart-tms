#pragma once
#ifndef _DICT_KEY_DAO_
#define _DICT_KEY_DAO_

#include <cstdint>
#include "BaseDAO.h"

class DictKeyDAO : public BaseDAO 
{
public:
	bool exists(int64_t dictKeyId);
};

#endif // !_DICT_KEY_DAO_
