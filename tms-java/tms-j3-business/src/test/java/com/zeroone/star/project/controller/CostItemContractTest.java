package com.zeroone.star.project.controller;

import com.zeroone.star.project.dto.j3.costitem.CostItemAddDTO;
import com.zeroone.star.project.query.PageQuery;
import com.zeroone.star.project.query.j3.costitem.CostItemQuery;
import com.zeroone.star.project.vo.JsonVO;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.media.ExampleObject;
import io.swagger.v3.oas.annotations.responses.ApiResponse;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.validation.Valid;
import org.junit.jupiter.api.Test;
import org.springframework.core.annotation.AnnotatedElementUtils;
import org.springdoc.core.annotations.ParameterObject;

import java.lang.reflect.Method;
import java.lang.reflect.Parameter;
import java.util.List;

import static org.assertj.core.api.Assertions.assertThat;

class CostItemContractTest {

    @Test
    void apiExposesPaginatedCostItemCrudWithVoRows() throws Exception {
        Class<?> apiType = Class.forName("com.zeroone.star.project.j3.costitem.CostItemApis");
        Class<?> voType = Class.forName("com.zeroone.star.project.vo.j3.costitem.CostItemVO");
        Class<?> queryType = Class.forName("com.zeroone.star.project.query.j3.costitem.CostItemQuery");
        Class<?> addDtoType = Class.forName("com.zeroone.star.project.dto.j3.costitem.CostItemAddDTO");
        Class<?> dtoType = Class.forName("com.zeroone.star.project.dto.j3.costitem.CostItemDTO");

        Method listMethod = apiType.getMethod("queryCostItemList", queryType);
        assertThat(listMethod.getGenericReturnType().getTypeName())
                .endsWith("PageDTO<" + voType.getName() + ">>");

        assertThat(apiType.getMethod("addCostItem", addDtoType).getReturnType())
                .isEqualTo(JsonVO.class);
        assertThat(apiType.getMethod("modifyCostItem", dtoType).getReturnType())
                .isEqualTo(JsonVO.class);
        assertThat(apiType.getMethod("removeCostItem", List.class).getReturnType())
                .isEqualTo(JsonVO.class);
    }

    @Test
    void queryAndAddDtoDefaultValuesMatchTheInteractionContract() throws Exception {
        PageQuery query = new CostItemQuery();
        assertThat(query.getPageIndex()).isEqualTo(1L);
        assertThat(query.getPageSize()).isEqualTo(10L);

        CostItemAddDTO addDTO = new CostItemAddDTO();
        assertThat(addDTO.getSeq()).isEqualTo(1);
        assertThat(addDTO.getType()).isEqualTo(1);
        assertThat(addDTO.getCategory()).isEqualTo(1);
    }

    @Test
    void controllerPublishesRequestAndResponseExamples() {
        Tag tag = AnnotatedElementUtils.findMergedAnnotation(CostItemController.class, Tag.class);
        assertThat(tag).isNotNull();
        assertThat(tag.name()).isEqualTo("费用项目");

        for (String methodName : List.of(
                "queryCostItemList", "addCostItem", "modifyCostItem", "removeCostItem")) {
            Method method = findMethod(methodName);
            assertThat(AnnotatedElementUtils.findMergedAnnotation(method, Operation.class))
                    .as("Operation annotation for %s", methodName)
                    .isNotNull();
            assertThat(AnnotatedElementUtils.findMergedAnnotation(method, ApiResponse.class))
                    .as("ApiResponse example for %s", methodName)
                    .isNotNull();
        }

        Method queryMethod = findMethod("queryCostItemList");
        assertThat(queryMethod.getParameters()[0].isAnnotationPresent(ParameterObject.class)).isTrue();

        for (String methodName : List.of("addCostItem", "modifyCostItem")) {
            Method method = findMethod(methodName);
            Parameter body = method.getParameters()[0];
            assertThat(body.isAnnotationPresent(Valid.class)).isTrue();
            ExampleObject requestExample = AnnotatedElementUtils
                    .findMergedAnnotation(method, io.swagger.v3.oas.annotations.parameters.RequestBody.class)
                    .content()[0].examples()[0];
            assertThat(requestExample.value()).contains("\"name\"", "\"type\"", "\"category\"");
        }
    }

    private Method findMethod(String methodName) {
        return java.util.Arrays.stream(CostItemController.class.getMethods())
                .filter(method -> method.getName().equals(methodName))
                .findFirst()
                .orElseThrow();
    }
}
