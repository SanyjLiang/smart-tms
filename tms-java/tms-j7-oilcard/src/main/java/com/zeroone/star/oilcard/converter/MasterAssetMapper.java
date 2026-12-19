package com.zeroone.star.oilcard.converter;

import com.zeroone.star.project.dto.j7.oil.oilm.UpdateConsumeAmountDTO;
import com.zeroone.star.project.dto.j7.oil.oilm.UpdateRechargeDTO;
import com.zeroone.star.oilcard.entity.OilCardBalanceRecordDO;
import org.mapstruct.Mapper;

/**
 * <p>
 * 油卡资产DTO映射器
 * <p>
 * @author melon
 * @since 2026-11-24
 */


@Mapper(componentModel = "spring")
public interface MasterAssetMapper {

    OilCardBalanceRecordDO toOilCardBalanceRecordDO(UpdateConsumeAmountDTO updateConsumeAmountDTO);

    OilCardBalanceRecordDO toOilCardBalanceRecordDO(UpdateRechargeDTO updateRechargeDTO);

}
