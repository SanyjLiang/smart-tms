package com.zeroone.star.statistics.service;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.query.j10.customer_service.cost.customerServiceCostQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j10.customer_service.cost.CustomerServiceCostVO;
import org.springframework.http.ResponseEntity;

import java.util.List;

/**
 * <p>
 * 描述：客服成本统计业务接口
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author j10组
 * @version 1.0.0
 */
public interface CustomerServiceCostService {

    JsonVO<PageDTO<CustomerServiceCostVO>> queryCustomerServiceCost(customerServiceCostQuery query);

    List<CustomerServiceCostVO> queryAllCustomerServiceCost(customerServiceCostQuery query);

    ResponseEntity<byte[]> exportCustomerServiceCostExcel(customerServiceCostQuery query);
}
