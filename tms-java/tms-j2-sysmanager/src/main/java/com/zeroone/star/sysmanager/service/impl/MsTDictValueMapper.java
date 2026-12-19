package com.zeroone.star.sysmanager.service.impl;

import com.zeroone.star.project.dto.j2.sm.dd.DictValueAddDTO;
import com.zeroone.star.project.dto.j2.sm.dd.DictValueDTO;
import com.zeroone.star.project.vo.j2.sm.dd.DictValueNameVO;
import com.zeroone.star.project.vo.j2.sm.dd.DictValueVO;
import com.zeroone.star.sysmanager.entity.TDictValue;
import org.mapstruct.Mapper;

@Mapper(componentModel = "spring", unmappedTargetPolicy = org.mapstruct.ReportingPolicy.IGNORE)
public interface MsTDictValueMapper {
    public TDictValue dictValueAddDTOtoTDictValue(DictValueAddDTO dictValueAddDTO);

    public DictValueDTO tDictValuetoDictValueDTO(TDictValue tDictValue);

    public TDictValue dictValueDTOtoTDictValue(DictValueDTO dictValueDTO);

    public DictValueNameVO tDictValuetoDictValueNameVO(TDictValue tDictValue);

    DictValueVO tDictValuetoDictValueVO(TDictValue tDictValue);
}
