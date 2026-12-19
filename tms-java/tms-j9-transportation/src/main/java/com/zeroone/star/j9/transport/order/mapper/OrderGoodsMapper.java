package com.zeroone.star.j9.transport.order.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.zeroone.star.j9.transport.order.entity.OrderGoodsDO;
import com.zeroone.star.project.vo.j9.order.OrderGoodsVO;
import java.util.List;
import org.apache.ibatis.annotations.Mapper;
import org.apache.ibatis.annotations.Param;

/** 订单货物保存及分页后的批量查询。 */
@Mapper
public interface OrderGoodsMapper extends BaseMapper<OrderGoodsDO> {
    List<OrderGoodsRow> selectGoods(@Param("orderIds") List<Long> orderIds,
                                    @Param("enterpriseId") Long enterpriseId);

    /** 内部查询行保留所属订单，避免逐条订单加载货物。 */
    @lombok.Getter
    @lombok.Setter
    class OrderGoodsRow extends OrderGoodsVO {
        private Long orderId;
    }
}
