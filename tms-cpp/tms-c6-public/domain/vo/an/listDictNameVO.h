#ifndef _LISTDICTNAME_VO_
#define _LISTDICTNAME_VO_

#include "../../GlobalInclude.h"
#include "domain/vo/BaseJsonVO.h"
#include "../../dto/an/listDictNameDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class DictNameListJsonVO : public ListJsonVO<ListDictNameDTO::Wrapper> {
    DTO_INIT(DictNameListJsonVO, ListJsonVO<ListDictNameDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_LISTDICTNAME_VO_
