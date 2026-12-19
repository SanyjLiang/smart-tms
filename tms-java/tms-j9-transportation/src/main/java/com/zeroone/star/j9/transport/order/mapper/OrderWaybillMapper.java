package com.zeroone.star.j9.transport.order.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.zeroone.star.j9.transport.waybill.entity.WaybillDO;
import org.apache.ibatis.annotations.Mapper;

/**
 * <p>描述：订单分配司机时插入运单用（不修改 waybill 包内的 WaybillMapper）</p>
 *
 * @author jager
 * @since 2026-12-01
 */
@Mapper
public interface OrderWaybillMapper extends BaseMapper<WaybillDO> {
}