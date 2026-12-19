package com.zeroone.star.j9.transport.order.util;

import com.zeroone.star.j9.transport.order.mapper.OrderMapper;
import com.zeroone.star.j9.transport.order.model.OrderSerialRecordRef;
import com.zeroone.star.j9.transport.order.model.OrderSerialRule;
import com.zeroone.star.project.enums.ResultStatus;
import com.zeroone.star.project.exception.BusinessException;
import jakarta.annotation.Resource;
import java.time.LocalDate;
import java.time.LocalDateTime;
import java.util.regex.Matcher;
import java.util.regex.Pattern;
import org.springframework.stereotype.Component;
import org.springframework.transaction.annotation.Propagation;
import org.springframework.transaction.annotation.Transactional;

/**
 * <p>描述：基于 t_serial_number / t_serial_number_record 的单号生成器</p>
 * <p>与订单号生成保持一致：按天锁定流水、递增、回写规则与统计表</p>
 *
 * @author jager
 * @since 2026-12-01
 */
@Component
public class SerialNumberGenerator {

    private static final Pattern TOKEN_PATTERN = Pattern.compile("\\[([a-zA-Z]+)]");

    @Resource
    private OrderMapper orderMapper;

    /**
     * 生成单号（必须在调用方事务中执行）
     *
     * @param businessName 规则业务名称，如“运单号”
     * @return 单号
     */
    @Transactional(propagation = Propagation.MANDATORY, rollbackFor = Exception.class)
    public String generate(String businessName) {
        OrderSerialRule rule = orderMapper.selectSerialRuleByBusinessName(businessName);
        if (rule == null || rule.getInitNumber() == null || rule.getInitNumber() < 1) {
            throw new BusinessException(ResultStatus.FAIL, "未配置单号生成规则（t_serial_number.business_name=" + businessName + "）");
        }

        LocalDate today = LocalDate.now();
        LocalDateTime now = LocalDateTime.now();
        OrderSerialRecordRef record = orderMapper.selectSerialRecordForUpdate(rule.getSerialNumberId(), today);
        long current = record != null && record.getLastNumber() != null
                ? record.getLastNumber() : rule.getInitNumber() - 1L;
        current++;

        String format = rule.getFormat() == null || rule.getFormat().isBlank()
                ? "[yyyy][mm][dd][nnnn]" : rule.getFormat();
        String number = formatSerial(format, today, current);

        if (record == null) {
            OrderSerialRecordRef created = new OrderSerialRecordRef();
            created.setSerialNumberId(rule.getSerialNumberId());
            created.setRecordDate(today);
            created.setLastNumber(current);
            created.setLastTime(now);
            created.setCount(1L);
            orderMapper.insertSerialRecord(created);
        } else {
            orderMapper.updateSerialRecordLastNumber(rule.getSerialNumberId(), today, current, now);
        }
        orderMapper.updateSerialRuleLastNumber(rule.getSerialNumberId(), current, now);
        return number;
    }

    /** 按格式渲染：[yyyy]/[yy]/[mm]/[dd]/[nnnn] */
    private String formatSerial(String format, LocalDate date, long number) {
        Matcher matcher = TOKEN_PATTERN.matcher(format);
        StringBuilder builder = new StringBuilder();
        while (matcher.find()) {
            String token = matcher.group(1);
            String value = switch (Character.toLowerCase(token.charAt(0))) {
                case 'y' -> token.length() == 4
                        ? String.valueOf(date.getYear())
                        : String.format("%02d", date.getYear() % 100);
                case 'm' -> String.format("%02d", date.getMonthValue());
                case 'd' -> String.format("%02d", date.getDayOfMonth());
                default -> String.format("%0" + token.length() + "d", number);
            };
            matcher.appendReplacement(builder, Matcher.quoteReplacement(value));
        }
        matcher.appendTail(builder);
        return builder.toString();
    }
}