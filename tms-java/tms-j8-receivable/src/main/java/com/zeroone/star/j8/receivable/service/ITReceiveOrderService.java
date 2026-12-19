package com.zeroone.star.j8.receivable.service;

import com.baomidou.mybatisplus.extension.service.IService;
import com.zeroone.star.j8.receivable.entity.TReceiveOrder;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.query.j8.receivable.ReceiveOrderQuery;
import com.zeroone.star.project.vo.j8.receivable.TotalVerificationVO;
import com.zeroone.star.project.vo.j8.receivable.VerificationVO;

/**
 * <p>
 * 收款单 服务类
 * </p>
 *
 * @author wumeng
 * @since 2026-11-25
 */
public interface ITReceiveOrderService extends IService<TReceiveOrder> {

    /**
     * 待核销列表
     */
    PageDTO<VerificationVO> queryPage(ReceiveOrderQuery query);

    /**
     * 核销金额统计
     */
    TotalVerificationVO stat(ReceiveOrderQuery query);
}
