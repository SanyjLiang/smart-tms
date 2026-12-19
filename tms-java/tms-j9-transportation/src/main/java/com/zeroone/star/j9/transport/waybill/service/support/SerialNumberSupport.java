package com.zeroone.star.j9.transport.waybill.service.support;

import com.zeroone.star.j9.transport.waybill.mapper.WaybillMapper;
import com.zeroone.star.project.enums.ResultStatus;
import com.zeroone.star.project.exception.BusinessException;
import org.springframework.stereotype.Component;

import java.sql.Timestamp;
import java.time.LocalDate;
import java.time.LocalDateTime;
import java.time.ZoneId;
import java.util.Locale;
import java.util.Map;
import java.util.concurrent.ThreadLocalRandom;
import java.util.regex.Matcher;
import java.util.regex.Pattern;

/**
 * 单号生成支撑组件：基于 t_serial_number 规则（FOR UPDATE 锁行 + 周期重置 + 随机步长）。
 * 供运单号（id=4）、合同编号（id=6）等共用；新增编号场景直接注入本组件复用。
 */
@Component
public class SerialNumberSupport {

    /** 运单号规则 */
    public static final int WAYBILL_SERIAL_NUMBER_ID = 4;
    /** 合同编号规则 */
    public static final int CONTRACT_SERIAL_NUMBER_ID = 6;

    private final WaybillMapper waybillMapper;

    public SerialNumberSupport(WaybillMapper waybillMapper) {
        this.waybillMapper = waybillMapper;
    }

    /**
     * 按 t_serial_number 规则生成下一个编号。
     *
     * @param serialNumberId     规则 ID
     * @param missingRuleMessage 规则不存在时的业务提示
     * @return 按格式渲染后的编号
     */
    public String generate(int serialNumberId, String missingRuleMessage) {
        Map<String, Object> config = waybillMapper.selectSerialNumberForUpdate(serialNumberId);
        if (config == null) {
            throw new BusinessException(ResultStatus.FAIL, missingRuleMessage);
        }

        String format = String.valueOf(config.get("format"));
        String ruleType = String.valueOf(config.get("rule_type")).toLowerCase(Locale.ROOT);
        int initNumber = ((Number) config.get("init_number")).intValue();
        int stepRange = ((Number) config.get("step_random_range")).intValue();
        Long lastNumber = config.get("last_number") == null
                ? null : ((Number) config.get("last_number")).longValue();
        LocalDateTime lastTime = toLocalDateTime(config.get("last_time"));
        LocalDateTime now = LocalDateTime.now();

        boolean reset = lastTime == null || !samePeriod(ruleType, lastTime, now);
        long nextNumber = reset || lastNumber == null ? initNumber : lastNumber;
        int step = stepRange > 1 ? ThreadLocalRandom.current().nextInt(1, stepRange + 1) : 1;
        nextNumber += step;

        waybillMapper.updateSerialNumber(serialNumberId, nextNumber, now);

        LocalDate recordDate = now.toLocalDate();
        Map<String, Object> record = waybillMapper.selectSerialNumberRecord(serialNumberId, recordDate);
        if (record == null) {
            waybillMapper.insertSerialNumberRecord(serialNumberId, recordDate, nextNumber, now, 1);
        } else {
            waybillMapper.updateSerialNumberRecord(serialNumberId, recordDate, nextNumber, now, 1);
        }

        return formatNumber(format, now, nextNumber);
    }

    private boolean samePeriod(String ruleType, LocalDateTime lastTime, LocalDateTime now) {
        return switch (ruleType) {
            case "year" -> lastTime.getYear() == now.getYear();
            case "month" -> lastTime.getYear() == now.getYear()
                    && lastTime.getMonthValue() == now.getMonthValue();
            case "day" -> lastTime.getYear() == now.getYear()
                    && lastTime.getDayOfYear() == now.getDayOfYear();
            default -> false;
        };
    }

    private String formatNumber(String format, LocalDateTime now, long number) {
        String result = format
                .replace("[yyyy]", String.valueOf(now.getYear()))
                .replace("[mm]", String.format(Locale.ROOT, "%02d", now.getMonthValue()))
                .replace("[dd]", String.format(Locale.ROOT, "%02d", now.getDayOfMonth()));
        Matcher matcher = Pattern.compile("\\[(n+)\\]").matcher(result);
        if (matcher.find()) {
            int width = matcher.group(1).length();
            result = matcher.replaceFirst(String.format(Locale.ROOT, "%0" + width + "d", number));
        }
        return result;
    }

    private LocalDateTime toLocalDateTime(Object value) {
        if (value instanceof LocalDateTime localDateTime) {
            return localDateTime;
        }
        if (value instanceof Timestamp timestamp) {
            return timestamp.toLocalDateTime();
        }
        if (value instanceof java.util.Date date) {
            return LocalDateTime.ofInstant(date.toInstant(), ZoneId.systemDefault());
        }
        return null;
    }
}
