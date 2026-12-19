package com.zeroone.star.project.service.impl;

import com.zeroone.star.project.dto.j3.goods.GoodsAddDTO;
import com.zeroone.star.project.entity.GoodsDO;
import org.mapstruct.Mapper;
import org.mapstruct.ReportingPolicy;

/**
 * <p>
 * 货物 MapStruct 转换器：DTO / DO 互转
 * </p>
 *
 * @author j3
 * @since 2026-11-24
 */
@Mapper(componentModel = "spring", unmappedTargetPolicy = ReportingPolicy.IGNORE)
public interface MsGoodsMapper {

    /**
     * GoodsAddDTO 转 GoodsDO（按同名映射 goodsName / goodsType / sort）
     *
     * @param dto 新增数据
     * @return 货物实体
     */
    GoodsDO goodsAddDtoToGoods(GoodsAddDTO dto);
}
