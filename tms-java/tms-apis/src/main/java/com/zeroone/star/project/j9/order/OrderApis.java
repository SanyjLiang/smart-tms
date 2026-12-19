package com.zeroone.star.project.j9.order;

import com.zeroone.star.project.dto.j9.order.OrderAddDTO;
import com.zeroone.star.project.dto.j9.order.OrderAssignDriverDTO;
import com.zeroone.star.project.dto.j9.order.OrderBatchShipperDTO;
import com.zeroone.star.project.dto.j9.order.OrderGoodsUpdateDTO;
import com.zeroone.star.project.dto.j9.order.OrderUpdateDTO;
import com.zeroone.star.project.query.j9.order.OrderPageQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j9.order.OrderDetailVO;
import com.zeroone.star.project.vo.j9.order.OrderImportResultVO;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.vo.j9.order.OrderListVO;
import org.springframework.http.ResponseEntity;
import org.springframework.web.multipart.MultipartFile;

/**
 * <p>描述：订单管理接口契约，整合新增、查询及小组其他订单操作</p>
 * <p>版权：&copy;01星球</p>
 *
 * @author j9
 * @version 1.0.0
 */
public interface OrderApis {

    JsonVO<Boolean> assignDriver(OrderAssignDriverDTO dto);

    JsonVO<Boolean> updateOrder(OrderUpdateDTO dto);

    JsonVO<Boolean> updateGoods(OrderGoodsUpdateDTO dto);

    JsonVO<Boolean> cancelOrder(Long orderId);

    JsonVO<Integer> batchModifyShipper(OrderBatchShipperDTO dto);


    ResponseEntity<byte[]> exportOrders(OrderPageQuery query);

    JsonVO<OrderImportResultVO> importOrders(MultipartFile file);



    /**
     * 新增订单。
     *
     * @param dto 订单基本信息、货物及路线地点
     * @return 新增订单ID
     */
    JsonVO<Long> addOrder(OrderAddDTO dto);

    /**
     * 按条件分页获取订单列表。
     *
     * @param query 分页及筛选条件
     * @return 订单分页数据
     */
    JsonVO<PageDTO<OrderListVO>> queryOrderPage(OrderPageQuery query);

    /**
     * 获取订单详情。
     *
     * @param orderId 订单ID
     * @return 订单基本信息、货物及路线地点
     */
    JsonVO<OrderDetailVO> getOrderDetail(Long orderId);
}
