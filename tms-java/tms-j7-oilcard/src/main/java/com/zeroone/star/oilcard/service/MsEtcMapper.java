package com.zeroone.star.oilcard.service;

import com.zeroone.star.oilcard.entity.EtcExcelImportForm;
import com.zeroone.star.oilcard.entity.TEtc;
import com.zeroone.star.project.dto.j7.oil.etcm.EtcmAddDTO;
import com.zeroone.star.project.dto.j7.oil.etcm.EtcmDTO;
import com.zeroone.star.project.vo.j7.oil.etcm.EtcmIdVO;
import com.zeroone.star.project.vo.j7.oil.etcm.EtcmVO;
import org.mapstruct.Mapper;
import org.mapstruct.ReportingPolicy;


@Mapper(componentModel = "spring", unmappedTargetPolicy = ReportingPolicy.IGNORE)
public interface MsEtcMapper {
    /**
     * EtcmAddDTO转换为TEtc
     * @param dto
     * @return
     */
    TEtc EtcmAddDtoToTEtc(EtcmAddDTO dto);

    /**
     * TEtc转换为EtcmVO
     * @param src
     * @return
     */
    EtcmVO TEtcToEtcmVO(TEtc src);

    /**
     * TEtc转换为EtcmIdVO
     * @param etc
     * @return
     */
    EtcmIdVO TEtcToEtcmIdVO(TEtc etc);

    /**
     * EtcmDTO转换为TEtc
     * @param dto
     * @return
     */
    TEtc EtcmDtoToTEtc(EtcmDTO dto);

    /**
     * EtcExcelImportForm转换为TEtc
     * @param r
     * @return
     */
    TEtc EtcExcelImportFormToTEtc(EtcExcelImportForm r);
}
