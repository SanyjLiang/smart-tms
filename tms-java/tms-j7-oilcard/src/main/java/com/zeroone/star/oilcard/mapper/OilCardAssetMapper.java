package com.zeroone.star.oilcard.mapper;

import com.zeroone.star.oilcard.entity.OilCardBalanceRecordDO;
import org.apache.ibatis.annotations.Mapper;
import org.apache.ibatis.annotations.Param;

import java.math.BigDecimal;

/**
 * <p>
 * description:油卡充值消耗mapper
 * <p>
 * @author melon
 * @since 2026-11-23
 */


@Mapper
public interface OilCardAssetMapper {


    /**
     * 校验油卡是否存在
     * @return 主ID值 or NULL
     */
    Long checkCardExist(@Param("oilCardId") Long oilCardId);

    /**
     * 增加油卡余额
     * @return 1成功0失败
     */
    int updateIncreaseBalance(@Param("oilCardId") Long oilCardId, @Param("balance") BigDecimal balance);

    /**
     * 减少油卡余额
     * @return 1成功0失败
     */
    int updateDecreaseBalance(@Param("oilCardId") Long oilCardId, @Param("balance") BigDecimal balance);

    /**
     * 写入交易记录
     * @return 1成功0失败
     */
    int insertBalanceRecord(OilCardBalanceRecordDO oilCardBalanceRecordDO);

    /**
     * 获取油卡余额
     * @return 余额
     */
    BigDecimal getOilCardBalance(@Param("oilCardId") Long oilCardId);

    /**
     * 获取记录主键ID
     * @return 主键ID
     */
    Long getRecordPrimaryId();
}
