package com.zeroone.star.j8.receivable.service;

/**
 * <p>
 * 描述：收款单单号生成 服务接口
 * </p>
 * <p>规则来自 t_serial_number：格式、初始值、步长随机数、上次序号与取号时间</p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author Featherwit022
 * @version 1.0.0
 */
public interface ITReceiveOrderNumberService {

    /**
     * 生成下一个收款单单号，规则 TMS-RO-yyyyMMdd-NNN，按日重置序号
     *
     * @return 收款单单号
     */
    String nextReceiveOrderNumber();
}