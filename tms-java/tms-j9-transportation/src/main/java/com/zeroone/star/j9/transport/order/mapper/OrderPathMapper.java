package com.zeroone.star.j9.transport.order.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.zeroone.star.j9.transport.order.entity.OrderPathDO;
import org.apache.ibatis.annotations.Mapper;

/** 订单地点持久化；查询必须在验证主表企业范围后进行。 */
@Mapper
public interface OrderPathMapper extends BaseMapper<OrderPathDO> {
}
