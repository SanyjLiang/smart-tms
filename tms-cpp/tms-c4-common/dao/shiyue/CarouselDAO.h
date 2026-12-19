#pragma once
#ifndef _CAROUSEL_DAO_
#define _CAROUSEL_DAO_

#include "BaseDAO.h"
#include "domain/do/shiyue/PicDO.h"

class CarouselDAO : public BaseDAO
{
public:
    /**
     * Query enabled carousel images of one type.
     * @param type placement type stored in t_pic.type
     * @return carousel images ordered by sequence
     */
    std::list<PtrPicDO> selectEnabledByType(int type);
};

#endif // !_CAROUSEL_DAO_
