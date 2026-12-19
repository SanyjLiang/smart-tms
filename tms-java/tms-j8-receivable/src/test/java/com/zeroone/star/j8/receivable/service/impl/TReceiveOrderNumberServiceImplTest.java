package com.zeroone.star.j8.receivable.service.impl;

import com.zeroone.star.j8.receivable.entity.TSerialNumber;
import com.zeroone.star.j8.receivable.mapper.TSerialNumberMapper;
import org.junit.jupiter.api.DisplayName;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.api.extension.ExtendWith;
import org.mockito.ArgumentCaptor;
import org.mockito.InjectMocks;
import org.mockito.Mock;
import org.mockito.junit.jupiter.MockitoExtension;

import java.time.LocalDate;
import java.time.LocalDateTime;
import java.time.format.DateTimeFormatter;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertTrue;
import static org.mockito.ArgumentMatchers.any;
import static org.mockito.ArgumentMatchers.anyLong;
import static org.mockito.ArgumentMatchers.eq;
import static org.mockito.Mockito.verify;
import static org.mockito.Mockito.when;

/**
 * <p>
 * 描述：收款单单号生成 单元测试，覆盖同日内递增、跨日重置与规则自动初始化
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author Featherwit022
 * @version 1.0.0
 */
@ExtendWith(MockitoExtension.class)
class TReceiveOrderNumberServiceImplTest {

    private static final String BUSINESS_NAME = "应收收款单";

    @Mock
    private TSerialNumberMapper serialNumberMapper;

    @InjectMocks
    private TReceiveOrderNumberServiceImpl receiveOrderNumberService;

    @Test
    @DisplayName("同一周期内递增：上次 012，本次 013")
    void nextNumber_whenSameDay_thenIncrease() {
        TSerialNumber rule = rule(12L, LocalDateTime.now().withNano(0));
        when(serialNumberMapper.selectByBusinessNameForUpdate(BUSINESS_NAME)).thenReturn(rule);
        when(serialNumberMapper.updateLastNumber(anyLong(), anyLong(), any())).thenReturn(1);

        String number = receiveOrderNumberService.nextReceiveOrderNumber();

        assertEquals("TMS-RO-" + today() + "-013", number);
        verify(serialNumberMapper).updateLastNumber(eq(100L), eq(13L), any());
    }

    @Test
    @DisplayName("跨日重置：昨天 012，今天从 001 开始")
    void nextNumber_whenNewDay_thenResetToInit() {
        TSerialNumber rule = rule(12L, LocalDateTime.now().minusDays(1).withNano(0));
        when(serialNumberMapper.selectByBusinessNameForUpdate(BUSINESS_NAME)).thenReturn(rule);
        when(serialNumberMapper.updateLastNumber(anyLong(), anyLong(), any())).thenReturn(1);

        String number = receiveOrderNumberService.nextReceiveOrderNumber();

        assertEquals("TMS-RO-" + today() + "-001", number);
    }

    @Test
    @DisplayName("首次使用：自动初始化单号规则并生成 001")
    void nextNumber_whenRuleAbsent_thenInitRule() {
        when(serialNumberMapper.selectByBusinessNameForUpdate(BUSINESS_NAME)).thenReturn(null);
        when(serialNumberMapper.insert(any(TSerialNumber.class))).thenReturn(1);
        when(serialNumberMapper.updateLastNumber(anyLong(), anyLong(), any())).thenReturn(1);

        String number = receiveOrderNumberService.nextReceiveOrderNumber();

        assertEquals("TMS-RO-" + today() + "-001", number);
        ArgumentCaptor<TSerialNumber> captor = ArgumentCaptor.forClass(TSerialNumber.class);
        verify(serialNumberMapper).insert(captor.capture());
        assertEquals(BUSINESS_NAME, captor.getValue().getBusinessName());
        assertEquals("TMS-RO-yyyyMMdd-[nnn]", captor.getValue().getFormat());
        assertEquals("day", captor.getValue().getRuleType());
        assertTrue(captor.getValue().getStepRandomRange() == 0);
    }

    private TSerialNumber rule(Long lastNumber, LocalDateTime lastTime) {
        TSerialNumber rule = new TSerialNumber();
        rule.setSerialNumberId(100L);
        rule.setBusinessName(BUSINESS_NAME);
        rule.setFormat("TMS-RO-yyyyMMdd-[nnn]");
        rule.setRuleType("day");
        rule.setInitNumber(1);
        rule.setStepRandomRange(0);
        rule.setLastNumber(lastNumber);
        rule.setLastTime(lastTime);
        return rule;
    }

    private String today() {
        return LocalDate.now().format(DateTimeFormatter.ofPattern("yyyyMMdd"));
    }
}