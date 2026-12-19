package com.zeroone.star.tmsap.service.AccountApplyServices;

import com.zeroone.star.project.dto.j5.ap.straw.PayOrderDTO;
import com.zeroone.star.tmsap.entity.TPayOrder;
import org.mapstruct.Mapper;
import org.mapstruct.ReportingPolicy;

import java.time.LocalDateTime;
import java.time.ZoneId;
import java.util.ArrayList;
import java.util.Date;
import java.util.List;

@Mapper(componentModel = "spring", unmappedTargetPolicy = ReportingPolicy.IGNORE)
public interface MsPayOrdersMapper {

    /**
     * 将支付订单DTO映射为单条支付订单实体，仅映射公共字段
     * （attachment、sequenceCode、payTime），付款单号需调用方设置
     */
    TPayOrder payOrderToTPayOrder(PayOrderDTO payOrderDTO);

    /**
     * Date转LocalDateTime，固定东八区（与@JsonFormat的GMT+8保持一致），
     * 避免MapStruct默认按JVM时区转换导致容器（UTC）环境下偏移8小时
     */
    default LocalDateTime dateToLocalDateTime(Date date) {
        return date == null ? null
                : date.toInstant().atZone(ZoneId.of("Asia/Shanghai")).toLocalDateTime();
    }

    /**
     * 将支付订单DTO展开为多条支付订单实体：
     * orderNumbers 中每个付款单编号对应一条记录，公共字段保持一致
     */
    default List<TPayOrder> payOrderToTPayOrderList(PayOrderDTO payOrderDTO) {
        List<TPayOrder> payOrders = new ArrayList<>();
        for (String orderNumber : payOrderDTO.getOrderNumbers()) {
            TPayOrder payOrder = payOrderToTPayOrder(payOrderDTO);
            payOrder.setPayOrderNumber(orderNumber);
            payOrders.add(payOrder);
        }
        return payOrders;
    }
}