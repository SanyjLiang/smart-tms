package com.zeroone.star.j8.receivable.service.impl;

import com.baomidou.mybatisplus.core.toolkit.IdWorker;
import com.zeroone.star.j8.receivable.constant.SubmitSettlementConstants;
import com.zeroone.star.j8.receivable.entity.TSerialNumber;
import com.zeroone.star.j8.receivable.mapper.TSerialNumberMapper;
import com.zeroone.star.j8.receivable.service.ITReceiveOrderNumberService;
import lombok.RequiredArgsConstructor;
import org.springframework.dao.DuplicateKeyException;
import org.springframework.stereotype.Service;

import java.time.LocalDateTime;
import java.time.temporal.ChronoUnit;
import java.util.concurrent.ThreadLocalRandom;
import java.util.regex.Matcher;
import java.util.regex.Pattern;

/**
 * <p>
 * 描述：收款单单号生成 实现
 * </p>
 * <p>取号规则来自 t_serial_number：format 决定样式，rule_type=day 时按日重置，
 * init_number 是每日起始序号，step_random_range 是步长随机上限，last_number/last_time 是上次取号结果。
 * 首次使用自动初始化「应收收款单」这条规则，格式 TMS-RO-yyyyMMdd-[nnn]</p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author Featherwit022
 * @version 1.0.0
 */
@Service
@RequiredArgsConstructor
public class TReceiveOrderNumberServiceImpl implements ITReceiveOrderNumberService {

    /**
     * 序号占位符：[nnn] 或 nnn，位数决定补零长度
     */
    private static final Pattern SERIAL_PLACEHOLDER = Pattern.compile("\\[?(n+)\\]?");

    /**
     * 单号初始序号缺省值
     */
    private static final int DEFAULT_INIT_NUMBER = 1;

    private final TSerialNumberMapper serialNumberMapper;

    @Override
    public String nextReceiveOrderNumber() {
        LocalDateTime now = LocalDateTime.now();
        TSerialNumber rule = loadRule();
        long nextNumber = nextNumber(rule, now);
        serialNumberMapper.updateLastNumber(rule.getSerialNumberId(), nextNumber, now);
        return formatNumber(rule.getFormat(), now, nextNumber);
    }

    /**
     * 取规则并加行锁；没有则初始化一条，交给唯一键兜住并发重复插入
     */
    private TSerialNumber loadRule() {
        TSerialNumber rule = serialNumberMapper.selectByBusinessNameForUpdate(
                SubmitSettlementConstants.RECEIVE_ORDER_SERIAL_BUSINESS_NAME);
        if (rule != null) {
            return rule;
        }
        TSerialNumber initRule = new TSerialNumber();
        initRule.setSerialNumberId(IdWorker.getId());
        initRule.setBusinessName(SubmitSettlementConstants.RECEIVE_ORDER_SERIAL_BUSINESS_NAME);
        initRule.setFormat(SubmitSettlementConstants.RECEIVE_ORDER_NUMBER_FORMAT);
        initRule.setRuleType(SubmitSettlementConstants.SERIAL_RULE_TYPE_DAY);
        initRule.setInitNumber(1);
        initRule.setStepRandomRange(0);
        initRule.setRemark("财务应收-提交核算 收款单单号");
        try {
            serialNumberMapper.insert(initRule);
            return initRule;
        } catch (DuplicateKeyException e) {
            // 并发初始化，另一个事务先插进去了，重新取一次带锁的行
            TSerialNumber existRule = serialNumberMapper.selectByBusinessNameForUpdate(
                    SubmitSettlementConstants.RECEIVE_ORDER_SERIAL_BUSINESS_NAME);
            if (existRule == null) {
                throw e;
            }
            return existRule;
        }
    }

    /**
     * 计算本次序号：周期内递增，跨周期回到初始值；有步长随机数时按随机步长前进
     */
    private long nextNumber(TSerialNumber rule, LocalDateTime now) {
        long initNumber = rule.getInitNumber() == null ? DEFAULT_INIT_NUMBER : rule.getInitNumber();
        Long lastNumber = rule.getLastNumber();
        if (lastNumber == null || isNewPeriod(rule.getRuleType(), rule.getLastTime(), now)) {
            return initNumber;
        }
        int stepRandomRange = rule.getStepRandomRange() == null ? 0 : rule.getStepRandomRange();
        long step = stepRandomRange > 0 ? 1L + ThreadLocalRandom.current().nextLong(stepRandomRange + 1L) : 1L;
        return lastNumber + step;
    }

    /**
     * 判断是否进入新的单号周期
     */
    private boolean isNewPeriod(String ruleType, LocalDateTime lastTime, LocalDateTime now) {
        if (lastTime == null || ruleType == null) {
            return false;
        }
        String type = ruleType.trim().toLowerCase();
        return switch (type) {
            case "day" -> !lastTime.toLocalDate().isEqual(now.toLocalDate());
            case "month" -> ChronoUnit.MONTHS.between(lastTime, now) != 0;
            case "year" -> lastTime.getYear() != now.getYear();
            default -> false;
        };
    }

    /**
     * 按格式串拼单号，支持 [yyyy]/[mm]/[dd]/[nnn] 及其不带方括号的写法
     */
    private String formatNumber(String format, LocalDateTime now, long number) {
        String template = format == null || format.isBlank()
                ? SubmitSettlementConstants.RECEIVE_ORDER_NUMBER_FORMAT : format;
        String result = template
                .replaceAll("(?i)yyyy", String.valueOf(now.getYear()))
                .replaceAll("(?i)mm", String.format("%02d", now.getMonthValue()))
                .replaceAll("(?i)dd", String.format("%02d", now.getDayOfMonth()));
        Matcher matcher = SERIAL_PLACEHOLDER.matcher(result);
        StringBuilder builder = new StringBuilder();
        while (matcher.find()) {
            int width = Math.max(matcher.group(1).length(), SubmitSettlementConstants.SERIAL_NUMBER_MIN_WIDTH);
            matcher.appendReplacement(builder, String.format("%0" + width + "d", number));
        }
        matcher.appendTail(builder);
        return builder.toString();
    }
}