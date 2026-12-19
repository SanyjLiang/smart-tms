package com.zeroone.star.j9.transport.order.service;

import com.zeroone.star.project.dto.j9.order.OrderAssignDriverDTO;
import com.zeroone.star.project.dto.j9.order.OrderBatchShipperDTO;
import com.zeroone.star.project.dto.j9.order.OrderGoodsUpdateDTO;
import com.zeroone.star.project.dto.j9.order.OrderUpdateDTO;
import com.zeroone.star.project.query.j9.order.OrderPageQuery;
import com.zeroone.star.project.vo.j9.order.OrderImportResultVO;
import org.springframework.web.multipart.MultipartFile;
import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j9.order.OrderAddDTO;
import com.zeroone.star.project.query.j9.order.OrderPageQuery;
import com.zeroone.star.project.vo.j9.order.OrderDetailVO;
import com.zeroone.star.project.vo.j9.order.OrderListVO;

/**
 * <p>描述：订单业务接口（批量改货主、导出、导入）</p>
 * <p>版权：&copy;01星球</p>
 *
 * @author j9
 * @version 1.0.0
 */

/** 订单新增与查询业务，企业范围取自经过认证的登录身份。 */
public interface OrderService {

    /**
     * 批量修改订单货主。
     *
     * @param dto          订单ID列表与新货主
     * @param enterpriseId 当前登录企业ID
     * @return 实际修改条数
     */
    int batchModifyShipper(OrderBatchShipperDTO dto, Long enterpriseId);

    /**
     * 按条件导出订单为 Excel。
     *
     * @param query        导出筛选条件，分页参数忽略
     * @param enterpriseId 当前登录企业ID
     * @return Excel 字节流
     */
    byte[] exportOrders(OrderPageQuery query, Long enterpriseId);

    /**
     * 从 Excel 导入订单。
     *
     * @param file         订单 Excel
     * @param enterpriseId 当前登录企业ID
     * @return 导入结果
     */
    OrderImportResultVO importOrders(MultipartFile file, Long enterpriseId);

    /** 在同一事务内保存订单、货物和地点，返回订单ID。 */
    Long saveOrder(OrderAddDTO dto, UserDTO user);

    /** 按当前企业及筛选条件分页查询订单。 */
    PageDTO<OrderListVO> listOrderPage(OrderPageQuery query, UserDTO user);

    /** 查询当前企业的未删除订单及其货物、地点。 */
    OrderDetailVO getOrderDetail(Long orderId, UserDTO user);

    /**
     * 取消订单 */
    void cancelOrder(Long orderId);

    /**
     * 修改订单货物 */
    void updateGoods(OrderGoodsUpdateDTO dto);

    /**
     *  修改订单 */
    void updateOrder(OrderUpdateDTO dto);

    /**
     *  分配司机（生成运单） */
    void assignDriver(OrderAssignDriverDTO dto);
}