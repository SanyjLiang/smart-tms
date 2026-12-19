package com.zeroone.star.sysmanager.service.impl;

import com.zeroone.star.project.dto.j2.sm.dd.DictTypeAddDTO;
import com.zeroone.star.project.dto.j2.sm.dd.DictTypeModifyDTO;
import com.zeroone.star.project.vo.j2.sm.dd.DictTypeVO;
import com.zeroone.star.sysmanager.entity.TDictKey;
import org.mapstruct.Mapper;

@Mapper(componentModel = "spring", unmappedTargetPolicy = org.mapstruct.ReportingPolicy.IGNORE)
public interface MsTDictKeyMapper {
    public TDictKey dictTypeAddDTOtoTDictKey(DictTypeAddDTO dictTypeAddDTO);

    public TDictKey dictTypeModifyDTOtoTDictKey(DictTypeModifyDTO dictTypeModifyDTO);

    DictTypeVO tDictKeytoDictTypeVO(TDictKey tDictKey);
}
