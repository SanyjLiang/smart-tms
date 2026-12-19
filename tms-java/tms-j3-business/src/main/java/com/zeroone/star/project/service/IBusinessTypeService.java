package com.zeroone.star.project.service;

import com.baomidou.mybatisplus.extension.service.IService;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j3.businesstype.BusinessTypeAddDTO;
import com.zeroone.star.project.dto.j3.businesstype.BusinessTypeDTO;
import com.zeroone.star.project.entity.BusinessTypeDo;
import com.zeroone.star.project.query.j3.businesstype.BusinessTypeQuery;
import com.zeroone.star.project.vo.j3.businesstype.BusinessTypeNameVO;
import com.zeroone.star.project.vo.j3.businesstype.BusinessTypeVO;

import java.util.List;

public interface IBusinessTypeService extends IService<BusinessTypeDo> {
    List<BusinessTypeNameVO> listNames();

    PageDTO<BusinessTypeVO> pageList(BusinessTypeQuery query);

    Long add(BusinessTypeAddDTO dto);

    Long modify(BusinessTypeDTO dto);

    List<Long> remove(List<Long> ids);
}
