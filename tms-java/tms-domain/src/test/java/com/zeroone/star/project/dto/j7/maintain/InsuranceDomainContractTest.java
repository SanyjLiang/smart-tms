package com.zeroone.star.project.dto.j7.maintain;

import com.fasterxml.jackson.databind.ObjectMapper;
import com.fasterxml.jackson.databind.json.JsonMapper;
import com.fasterxml.jackson.datatype.jsr310.JavaTimeModule;
import com.zeroone.star.project.vo.j7.maintain.InsuranceExportVO;
import jakarta.validation.Validation;
import jakarta.validation.Validator;
import org.apache.fesod.sheet.annotation.ExcelProperty;
import org.apache.fesod.sheet.annotation.write.style.ColumnWidth;
import org.junit.jupiter.api.BeforeAll;
import org.junit.jupiter.api.Test;

import java.lang.reflect.Field;
import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.Arrays;
import java.util.Collections;
import java.util.Comparator;
import java.util.List;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertTrue;

class InsuranceDomainContractTest {

    private static Validator validator;

    @BeforeAll
    static void setUpValidator() {
        validator = Validation.buildDefaultValidatorFactory().getValidator();
    }

    @Test
    void acceptsValidVehicleAndTrailerInsurance() {
        assertTrue(validator.validate(validAddDTO(1)).isEmpty());
        assertTrue(validator.validate(validAddDTO(2)).isEmpty());
    }

    @Test
    void rejectsInvalidTypesAmountsAndEmptyDeleteList() {
        InsuranceAddDTO invalid = validAddDTO(3);
        invalid.setInsuranceType(7);
        invalid.setInsuranceAmount(new BigDecimal("1234567890.123"));
        assertFalse(validator.validate(invalid).isEmpty());

        InsuranceAddDTO negativeAmount = validAddDTO(1);
        negativeAmount.setInsuranceAmount(new BigDecimal("-0.01"));
        assertTrue(validator.validate(negativeAmount).stream()
                .anyMatch(violation -> "insuranceAmount".equals(violation.getPropertyPath().toString())));

        InsuranceBatchDeleteDTO deleteDTO = new InsuranceBatchDeleteDTO();
        deleteDTO.setInsuranceIds(Collections.emptyList());
        assertFalse(validator.validate(deleteDTO).isEmpty());

        InsuranceModifyDTO modifyDTO = new InsuranceModifyDTO();
        assertTrue(validator.validateProperty(modifyDTO, "insuranceId").stream()
                .anyMatch(violation -> "insuranceId".equals(violation.getPropertyPath().toString())));
    }

    @Test
    void serializesStronglyTypedDatesAndAmounts() throws Exception {
        ObjectMapper mapper = JsonMapper.builder()
                .addModule(new JavaTimeModule())
                .build();
        InsuranceAddDTO source = validAddDTO(1);

        String json = mapper.writeValueAsString(source);
        assertTrue(json.contains("\"effectDate\":\"2026-01-01\""));
        assertTrue(json.contains("\"insuranceAmount\":1000.00"));

        InsuranceAddDTO restored = mapper.readValue(json, InsuranceAddDTO.class);
        assertEquals(LocalDate.of(2026, 1, 1), restored.getEffectDate());
        assertEquals(new BigDecimal("1000.00"), restored.getInsuranceAmount());
    }

    @Test
    void keepsExcelColumnsInPrototypeOrder() {
        List<Field> fields = Arrays.stream(InsuranceExportVO.class.getDeclaredFields())
                .filter(field -> field.isAnnotationPresent(ExcelProperty.class))
                .sorted(Comparator.comparingInt(
                        field -> field.getAnnotation(ExcelProperty.class).index()))
                .toList();

        List<String> headers = fields.stream()
                .map(field -> field.getAnnotation(ExcelProperty.class).value()[0])
                .toList();

        assertEquals(List.of(
                "保单号", "保险类型", "保险金额", "保险单费用", "投保时间", "有效期至",
                "登记日期", "备注", "保险公司", "保险对象", "创建人", "创建时间"), headers);
        assertTrue(fields.stream().allMatch(field -> field.isAnnotationPresent(ColumnWidth.class)));
    }

    private static InsuranceAddDTO validAddDTO(int moduleType) {
        InsuranceAddDTO dto = new InsuranceAddDTO();
        dto.setModuleType(moduleType);
        dto.setModuleId(1001L);
        dto.setInsuranceCompanyCode("PICC");
        dto.setPolicyNumber("76124s2215691");
        dto.setInsuranceType(1);
        dto.setInsuranceAmount(new BigDecimal("1000.00"));
        dto.setPolicyInsuranceAmount(new BigDecimal("500.00"));
        dto.setEffectDate(LocalDate.of(2026, 1, 1));
        dto.setExpireDate(LocalDate.of(2026, 12, 31));
        dto.setEnrollDate(LocalDate.of(2026, 1, 1));
        return dto;
    }
}
