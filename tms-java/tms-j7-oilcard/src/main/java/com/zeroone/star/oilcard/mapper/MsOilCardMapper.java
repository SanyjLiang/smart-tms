package com.zeroone.star.oilcard.mapper;

import com.zeroone.star.project.dto.j7.oil.oilm.OilCardAddDTO;
import com.zeroone.star.project.dto.j7.oil.oilm.OilCardModifyDTO;
import com.zeroone.star.oilcard.entity.OilCard;
import com.zeroone.star.project.vo.j7.oil.oilm.OilCardVO;
import org.mapstruct.Mapper;
import org.mapstruct.Mapping;
import org.mapstruct.MappingConstants;

@Mapper(componentModel = MappingConstants.ComponentModel.SPRING)
public interface MsOilCardMapper {
    /**
     * OilCard to OilCardModifyDTO（带主键，用于详情/回显）
     * @param oilCard oilCard
     * @return OilCardModifyDTO
     */
    OilCardModifyDTO oilCardToOilCardDTO(OilCard oilCard);

    /**
     * OilCardAddDTO to OilCard（新增）
     * @param oilCardAddDTO oilCardAddDTO
     * @return OilCard
     */
    OilCard oilCardAddDtoToOilCard(OilCardAddDTO oilCardAddDTO);

    /**
     * OilCardModifyDTO to OilCard（修改）
     * @param oilCardModifyDTO oilCardModifyDTO
     * @return OilCard
     */
    @Mapping(target = "beginBalance", ignore = true)
    @Mapping(target = "balance", ignore = true)
    @Mapping(target = "preDistributionBalance", ignore = true)
    @Mapping(target = "password", ignore = true)
    @Mapping(target = "type", ignore = true)
    @Mapping(target = "masterOilCardId", ignore = true)
    @Mapping(target = "enterpriseId", ignore = true)
    OilCard oilCardDtoToOilCard(OilCardModifyDTO oilCardModifyDTO);

    /**
     * OilCard to OilCardVO（列表视图对象）
     * @param oilCard oilCard
     * @return OilCardVO
     */
    OilCardVO oilCardToOilCardVO(OilCard oilCard);
}