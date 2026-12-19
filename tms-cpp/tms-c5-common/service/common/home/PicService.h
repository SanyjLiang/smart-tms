#ifndef PIC_SERVICE_H
#include "domain/GlobalInclude.h"
#define PIC_SERVICE_H
#include <cstdint>
#include "domain/query/common/home/PicQuery.h"
#include "domain/dto/common/home/PicDTO.h"

class PicService
{
public:
    PicListDTO::Wrapper queryPicList(const PicQuery::Wrapper& query, const PayloadDTO& payload);
};

#endif // !PIC_SERVICE_H
