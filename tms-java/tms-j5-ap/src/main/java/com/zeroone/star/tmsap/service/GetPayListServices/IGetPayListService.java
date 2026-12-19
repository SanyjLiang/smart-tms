package com.zeroone.star.tmsap.service.GetPayListServices;

import com.baomidou.mybatisplus.extension.service.IService;
import com.zeroone.star.project.dto.j5.ap.TwT.PayOrderCreateDTO;
import com.zeroone.star.project.vo.j5.ap.TwT.PayOrderDetailVO;
import com.zeroone.star.tmsap.entity.TPayOrder;
import com.zeroone.star.tmsap.enums.PayOrderAuditResult;
//import com.zeroone.star.tmsap.enums.PayOrderAuditResult;

/**
 * <p>
 * 描述：付款单业务接口（获取付款单、新增付款单、修改审核状态）
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author j5-ap
 * @version 1.0.0
 */
public interface IGetPayListService extends IService<TPayOrder> {

    /**
     * 获取付款单详情（主表 + 支付信息 + 收款信息 + 费用明细）
     *
     * @param payOrderId 付款单id
     * @return 详情，不存在返回 null
     */
    PayOrderDetailVO getDetail(Long payOrderId);

    /**
     * 新增付款单
     *
     * @param dto 付款单信息
     * @return 新建付款单id
     */
    Long createPayOrder(PayOrderCreateDTO dto);

    /**
     * 修改付款单审核状态
     *
     * @param payOrderId  付款单id
     * @param auditStatus 目标审核状态
     * @return 处理结果，用于控制层区分成功与具体失败原因
     */
    PayOrderAuditResult updateAuditStatus(Long payOrderId, Integer auditStatus);
}
