package com.zeroone.star.j9.transport.waybill.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.zeroone.star.j9.transport.waybill.entity.WaybillVoucherDO;
import com.zeroone.star.j9.transport.waybill.entity.WaybillVoucherDO;
import org.apache.ibatis.annotations.Mapper;
import org.apache.ibatis.annotations.Param;
import org.apache.ibatis.annotations.Select;
import org.apache.ibatis.annotations.Update;
import org.apache.ibatis.annotations.Param;

import java.math.BigDecimal;

/**
 * 运单凭证 Mapper。
 * 磅单重量存放在 t_waybill，按凭证类型（1装货/2卸货）读写对应列；
 * 所有跨表 SQL 均以 waybill_id + enterprise_id 双限，保证企业隔离。
 */
import java.util.List;

/**
 * 运单凭证的数据访问接口。
 */
@Mapper
public interface WaybillVoucherMapper extends BaseMapper<WaybillVoucherDO> {

    /**
     * 查询装货磅单重量。
     */
    @Select("SELECT load_pound_list_quantity FROM t_waybill WHERE waybill_id = #{waybillId} AND enterprise_id = #{enterpriseId}")
    BigDecimal selectLoadPoundQuantity(@Param("waybillId") Long waybillId, @Param("enterpriseId") Long enterpriseId);

    /**
     * 查询卸货磅单重量。
     */
    @Select("SELECT unload_pound_list_quantity FROM t_waybill WHERE waybill_id = #{waybillId} AND enterprise_id = #{enterpriseId}")
    BigDecimal selectUnloadPoundQuantity(@Param("waybillId") Long waybillId, @Param("enterpriseId") Long enterpriseId);

    /**
     * 更新装货磅单重量。
     */
    @Update("UPDATE t_waybill SET load_pound_list_quantity = #{quantity} WHERE waybill_id = #{waybillId} AND enterprise_id = #{enterpriseId}")
    int updateLoadPoundQuantity(@Param("waybillId") Long waybillId, @Param("enterpriseId") Long enterpriseId, @Param("quantity") BigDecimal quantity);

    /**
     * 更新卸货磅单重量。
     */
    @Update("UPDATE t_waybill SET unload_pound_list_quantity = #{quantity} WHERE waybill_id = #{waybillId} AND enterprise_id = #{enterpriseId}")
    int updateUnloadPoundQuantity(@Param("waybillId") Long waybillId, @Param("enterpriseId") Long enterpriseId, @Param("quantity") BigDecimal quantity);

    /**
     * 读取带有磅单附件的装货、卸货凭证。
     *
     * @param waybillId 运单主键
     * @return 包含凭证类型和原始附件路径的记录。查无有效附件时返回空列表
     */
    List<WaybillVoucherDO> selectPoundListVouchersByWaybillId(@Param("waybillId") Long waybillId);

}