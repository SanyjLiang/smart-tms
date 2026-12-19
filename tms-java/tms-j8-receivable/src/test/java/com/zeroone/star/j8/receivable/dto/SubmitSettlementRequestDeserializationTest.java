package com.zeroone.star.j8.receivable.dto;

import com.fasterxml.jackson.databind.ObjectMapper;
import com.zeroone.star.j8.receivable.config.FlexibleLocalDateTimeDeserializer;
import com.zeroone.star.j8.receivable.exception.RequestBodyExceptionHandler;
import com.zeroone.star.project.dto.j8.receivable.SubmitAndInvoiceDTO;
import com.zeroone.star.project.dto.j8.receivable.SubmitSettlementDTO;
import com.zeroone.star.project.vo.JsonVO;
import org.junit.jupiter.api.DisplayName;
import org.junit.jupiter.api.Test;
import org.springframework.http.converter.HttpMessageNotReadableException;
import org.springframework.http.converter.json.Jackson2ObjectMapperBuilder;
import org.springframework.mock.http.MockHttpInputMessage;

import java.time.LocalDateTime;
import java.util.List;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertNull;
import static org.junit.jupiter.api.Assertions.assertTrue;

/**
 * <p>
 * 描述：提交核算入参的 JSON 反序列化用例。
 * 覆盖调试工具最常见的两种误传：数组字段传成单独数字、未填的时间字段传成空串
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author Featherwit022
 * @version 1.0.0
 */
class SubmitSettlementRequestDeserializationTest {

    /**
     * 与 JacksonInit 一致：用 builder 先把内置 java.time 模块装好，再覆盖 LocalDateTime 反序列化器
     */
    private final ObjectMapper objectMapper = Jackson2ObjectMapperBuilder.json()
            .deserializerByType(LocalDateTime.class, new FlexibleLocalDateTimeDeserializer())
            .build();

    @Test
    @DisplayName("运单ID传成单个数字：按单元素数组接收，不再报 JSON parse error")
    void waybillIds_whenScalar_thenAcceptAsSingleElement() throws Exception {
        SubmitSettlementDTO dto = objectMapper.readValue(
                "{\"waybillIds\":1}", SubmitSettlementDTO.class);

        assertEquals(List.of(1L), dto.getWaybillIds());
    }

    @Test
    @DisplayName("运单ID传成标准数组：原样接收")
    void waybillIds_whenArray_thenKeepAll() throws Exception {
        SubmitAndInvoiceDTO dto = objectMapper.readValue(
                "{\"waybillIds\":[1,2,3]}", SubmitAndInvoiceDTO.class);

        assertEquals(List.of(1L, 2L, 3L), dto.getWaybillIds());
    }

    @Test
    @DisplayName("业务日期传空串：按未传处理，交给 @NotNull 报业务提示")
    void businessDate_whenBlank_thenNull() throws Exception {
        SubmitSettlementDTO dto = objectMapper.readValue(
                "{\"waybillIds\":[1],\"businessDate\":\"\"}", SubmitSettlementDTO.class);

        assertNull(dto.getBusinessDate());
    }

    @Test
    @DisplayName("业务日期支持空格分隔、ISO 与纯日期三种写法")
    void businessDate_whenCommonFormats_thenParsed() throws Exception {
        LocalDateTime expected = LocalDateTime.of(2026, 11, 18, 9, 30);

        assertEquals(expected, objectMapper.readValue(
                "{\"businessDate\":\"2026-11-18 09:30:00\"}", SubmitSettlementDTO.class).getBusinessDate());
        assertEquals(expected, objectMapper.readValue(
                "{\"businessDate\":\"2026-11-18T09:30:00\"}", SubmitSettlementDTO.class).getBusinessDate());
        assertEquals(LocalDateTime.of(2026, 11, 18, 0, 0), objectMapper.readValue(
                "{\"businessDate\":\"2026-11-18\"}", SubmitSettlementDTO.class).getBusinessDate());
    }

    @Test
    @DisplayName("并开票报文：数组、日期、税点与受票方信息一次性反序列化")
    void submitAndInvoice_whenFullPayload_thenMapped() throws Exception {
        String json = "{\"waybillIds\":1,\"businessDate\":\"2026-11-18 09:30:00\","
                + "\"taxPoint\":0.06,\"invoiceType\":1,\"invoiceKindType\":1,"
                + "\"invoiceName\":\"深圳某某物流有限公司\",\"invoiceNo\":\"91440300MA5FXXXX1X\","
                + "\"receivePerson\":\"张三\",\"receivePersonPhone\":\"13800000000\","
                + "\"receiveAddress\":\"科技园XX大厦18楼\"}";

        SubmitAndInvoiceDTO dto = objectMapper.readValue(json, SubmitAndInvoiceDTO.class);

        assertEquals(List.of(1L), dto.getWaybillIds());
        assertEquals(LocalDateTime.of(2026, 11, 18, 9, 30), dto.getBusinessDate());
        assertEquals("张三", dto.getReceivePerson());
        assertNull(dto.getInvoiceAmount());
        assertNull(dto.getEmail());
    }

    @Test
    @DisplayName("报文解析失败：返回 9995 上传参数异常，并带可读原因")
    void malformedBody_thenReturnParamsInvalid() {
        RequestBodyExceptionHandler handler = new RequestBodyExceptionHandler();
        HttpMessageNotReadableException exception = new HttpMessageNotReadableException(
                "JSON parse error: mock", new MockHttpInputMessage(new byte[0]));

        JsonVO<Void> result = handler.handleNotReadable(exception);

        assertEquals(9995, result.getCode());
        assertTrue(result.getMessage().startsWith("请求体格式错误："));
    }
}
