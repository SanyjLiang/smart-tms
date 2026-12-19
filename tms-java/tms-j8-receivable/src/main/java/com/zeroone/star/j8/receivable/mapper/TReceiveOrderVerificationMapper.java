package com.zeroone.star.j8.receivable.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.zeroone.star.j8.receivable.entity.TReceiveOrderVerification;
import org.apache.ibatis.annotations.Param;
import org.apache.ibatis.annotations.Select;

import java.math.BigDecimal;

/**
 * <p>
 * 收款单-核销记录 Mapper 接口
 * </p>
 *
 * @author saber
 * @since 2026-11-24
 */
public interface TReceiveOrderVerificationMapper extends BaseMapper<TReceiveOrderVerification> {

    @Select("select ifnull(sum(verification_amount),0) from t_receive_order_verification a where a.receive_order_id=#{id}")
    public BigDecimal selectTotalVerificationAmount(@Param("id") Long id);
}
