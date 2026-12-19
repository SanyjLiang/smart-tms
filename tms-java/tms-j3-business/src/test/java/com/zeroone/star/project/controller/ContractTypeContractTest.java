
package com.zeroone.star.project.controller;

import com.zeroone.star.project.dto.j3.contracttype.ContractTypeAddDTO;
import com.zeroone.star.project.dto.j3.contracttype.ContractTypeDTO;
import com.zeroone.star.project.query.j3.contracttype.ContractTypeQuery;
import jakarta.validation.Validation;
import jakarta.validation.ValidatorFactory;
import org.junit.jupiter.api.Test;

import static org.assertj.core.api.Assertions.assertThat;

class ContractTypeContractTest {

    // 测试1：分页默认参数
    @Test
    void testDefaultPageQuery() {
        ContractTypeQuery query = new ContractTypeQuery();

        assertThat(query.getPageIndex()).isEqualTo(1L);
        assertThat(query.getPageSize()).isEqualTo(10L);
    }

    // 测试2：合法新增参数
    @Test
    void testValidAddDTO() {
        ContractTypeAddDTO dto = new ContractTypeAddDTO();
        dto.setName("测试合同类型");
        dto.setSeq(99);
        dto.setTemplateId(1L);

        try (ValidatorFactory factory =
                     Validation.buildDefaultValidatorFactory()) {
            assertThat(factory.getValidator().validate(dto))
                    .isEmpty();
        }
    }

    // 测试3：新增必填参数不能为空
    @Test
    void testInvalidAddDTO() {
        ContractTypeAddDTO dto = new ContractTypeAddDTO();
        dto.setName("");
        dto.setSeq(null);

        try (ValidatorFactory factory =
                     Validation.buildDefaultValidatorFactory()) {
            assertThat(factory.getValidator().validate(dto))
                    .extracting(v -> v.getPropertyPath().toString())
                    .contains("name", "seq", "templateId");
        }
    }

    // 测试4：修改时合同类型ID必须为正数
    @Test
    void testInvalidContractTypeId() {
        ContractTypeDTO dto = new ContractTypeDTO();
        dto.setContractTypeId(0L);
        dto.setName("测试合同类型");
        dto.setSeq(99);
        dto.setTemplateId(1L);

        try (ValidatorFactory factory =
                     Validation.buildDefaultValidatorFactory()) {
            assertThat(factory.getValidator().validate(dto))
                    .extracting(v -> v.getPropertyPath().toString())
                    .contains("contractTypeId");
        }
    }
}
