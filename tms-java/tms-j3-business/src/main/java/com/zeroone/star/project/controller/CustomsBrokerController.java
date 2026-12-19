package com.zeroone.star.project.controller;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j3.customsbroker.CustomsBrokerAddDTO;
import com.zeroone.star.project.dto.j3.customsbroker.CustomsBrokerDTO;
import com.zeroone.star.project.j3.customsbroker.CustomsBrokerApis;
import com.zeroone.star.project.query.j3.customsbroker.CustomsBrokerQuery;
import com.zeroone.star.project.service.CustomsBrokerService;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j3.customsbroker.CustomsBrokerVO;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.Parameter;
import io.swagger.v3.oas.annotations.media.Content;
import io.swagger.v3.oas.annotations.media.ExampleObject;
import io.swagger.v3.oas.annotations.media.Schema;
import io.swagger.v3.oas.annotations.responses.ApiResponse;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.validation.Valid;
import org.springdoc.core.annotations.ParameterObject;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.validation.annotation.Validated;
import org.springframework.web.bind.annotation.*;
import java.util.List;

/**
 * <p>
 * 描述：报关行前端控制器
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author j3
 * @version 1.0.0
 */
@Validated
@RestController
@Tag(name = "报关行", description = "业务资料 - 报关行管理")
@RequestMapping("/customs-broker")
public class CustomsBrokerController implements CustomsBrokerApis {
    @Autowired
    private CustomsBrokerService customsBrokerService;

    @GetMapping("query-list")
    @Operation(summary = "获取报关行列表（条件+分页）", description = "支持关键字、创建时间范围、禁用状态筛选，分页参数 pageIndex/pageSize 默认 1/10")
    @ApiResponse(responseCode = "200", description = "查询成功", useReturnTypeSchema = true,
            content = @Content(mediaType = "application/json",
                    schema = @Schema(implementation = CustomsBrokerPageResponse.class),
                    examples = @ExampleObject(name = "报关行分页查询响应", value = """
                            {
                              "code": 10000,
                              "message": "操作成功",
                              "data": {
                                "pageIndex": 1,
                                "pageSize": 10,
                                "total": 1,
                                "pages": 1,
                                "rows": [
                                  {
                                    "customsBrokerId": 1001,
                                    "customsBrokerShortName": "中外运报关",
                                    "customsBrokerCode": "SINOTRANS",
                                    "customsBrokerName": "中外运报关有限公司",
                                    "province": "310000",
                                    "provinceName": "上海市",
                                    "city": "310100",
                                    "cityName": "上海市",
                                    "district": "310115",
                                    "districtName": "浦东新区",
                                    "address": "浦东新区机场大道100号",
                                    "contact": "李伟",
                                    "contactPhone": "021-58881234",
                                    "remark": "空运报关业务",
                                    "disabledFlag": 0,
                                    "createUserName": "张明",
                                    "createTime": "2026-11-20 10:00:00"
                                  }
                                ]
                              }
                            }
                            """)))
    @Override
    public JsonVO<PageDTO<CustomsBrokerVO>> queryCustomsBrokerList(@Valid @ParameterObject CustomsBrokerQuery query) {
        try {
            return JsonVO.success(customsBrokerService.queryCustomsBrokerList(query));
        } catch (IllegalArgumentException | IllegalStateException e) {
            return JsonVO.fail(e.getMessage());
        }
    }

    @PostMapping("add-customs-broker")
    @Operation(summary = "新增报关行", description = "报关行简称与编号必填，编号不可重复")
    @io.swagger.v3.oas.annotations.parameters.RequestBody(required = true, description = "新增报关行请求参数",
            content = @Content(mediaType = "application/json",
                    examples = @ExampleObject(name = "新增报关行请求", value = """
                            {
                              "customsBrokerShortName": "中外运报关",
                              "customsBrokerCode": "SINOTRANS",
                              "customsBrokerName": "中外运报关有限公司",
                              "province": "310000",
                              "provinceName": "上海市",
                              "city": "310100",
                              "cityName": "上海市",
                              "district": "310115",
                              "districtName": "浦东新区",
                              "address": "浦东新区机场大道100号",
                              "contact": "李伟",
                              "contactPhone": "021-58881234",
                              "remark": "空运报关业务",
                              "disabledFlag": 0
                            }
                            """)))
    @ApiResponse(responseCode = "200", description = "新增成功", useReturnTypeSchema = true,
            content = @Content(mediaType = "application/json",
                    schema = @Schema(implementation = CustomsBrokerIdResponse.class),
                    examples = @ExampleObject(name = "新增报关行响应", value = "{\"code\":10000,\"message\":\"操作成功\",\"data\":1}")))
    @Override
    public JsonVO<Long> addCustomsBroker(@Valid @RequestBody CustomsBrokerAddDTO dto) {
        try {
            Long id = customsBrokerService.addCustomsBroker(dto);
            if (id == null) {
                return JsonVO.fail("新增报关行失败");
            }
            return JsonVO.success(id);
        } catch (IllegalArgumentException | IllegalStateException e) {
            return JsonVO.fail(e.getMessage());
        }
    }

    /**
     * 修改报关行
     * @param dto 修改报关行请求参数
     * @return 修改报关行响应参数
     * author: 祝鸣泽
     */
    @PutMapping("modify-customs-broker")
    @Operation(summary = "修改报关行", description = "根据customsBrokerId更新报关行信息，报关行简称与编号必填，编号不可重复")
    @io.swagger.v3.oas.annotations.parameters.RequestBody(required = true, description = "修改报关行请求参数",
            content = @Content(mediaType = "application/json",
                    examples = @ExampleObject(name = "修改报关行请求", value = """
                            {
                              "customsBrokerId": 1,
                              "customsBrokerShortName": "中外运报关",
                              "customsBrokerCode": "SINOTRANS",
                              "customsBrokerName": "中外运报关有限公司",
                              "province": "310000",
                              "provinceName": "上海市",
                              "city": "310100",
                              "cityName": "上海市",
                              "district": "310115",
                              "districtName": "浦东新区",
                              "address": "浦东新区机场大道100号",
                              "contact": "李伟",
                              "contactPhone": "021-58881234",
                              "remark": "空运报关业务",
                              "disabledFlag": 0
                            }
                            """)))
    @ApiResponse(responseCode = "200", description = "修改成功", useReturnTypeSchema = true,
            content = @Content(mediaType = "application/json",
                    schema = @Schema(implementation = CustomsBrokerIdResponse.class),
                    examples = @ExampleObject(name = "修改报关行响应", value = "{\"code\":10000,\"message\":\"操作成功\",\"data\":1}")))
    @Override
    public JsonVO<Long> modifyCustomsBroker(@Valid @RequestBody CustomsBrokerDTO dto) {
        try {
            return JsonVO.success(customsBrokerService.modifyCustomsBroker(dto));
        } catch (IllegalArgumentException | IllegalStateException e) {
            return JsonVO.fail(e.getMessage());
        }
    }

    /**
     * 删除报关行
     * @param ids 要删除的报关行编号
     * @return 删除报关行响应参数
     * author: 祝鸣泽
     */
    @DeleteMapping("remove-customs-broker")
    @Operation(summary = "删除报关行", description = "支持批量删除")
    @ApiResponse(responseCode = "200", description = "删除成功", useReturnTypeSchema = true,
            content = @Content(mediaType = "application/json",
                    schema = @Schema(implementation = CustomsBrokerRemoveResponse.class),
                    examples = @ExampleObject(name = "删除报关行响应", value = "{\"code\":10000,\"message\":\"操作成功\",\"data\":[1,2]}")))
    @Override
    public JsonVO<List<Long>> removeCustomsBroker(
            @Parameter(description = "要删除的报关行编号", required = true, example = "[1,2]")
            @RequestParam("ids") List<Long> ids) {
        try {
            return JsonVO.success(customsBrokerService.removeCustomsBroker(ids));
        } catch (IllegalArgumentException | IllegalStateException e) {
            return JsonVO.fail(e.getMessage());
        }
    }

    /**
     * Knife4j 使用的报关行分页响应结构。
     */
    public static class CustomsBrokerPageResponse extends JsonVO<PageDTO<CustomsBrokerVO>> {
    }

    /**
     * Knife4j 使用的报关行编号响应结构。
     */
    public static class CustomsBrokerIdResponse extends JsonVO<Long> {
    }

    /**
     * Knife4j 使用的批量删除响应结构。
     */
    public static class CustomsBrokerRemoveResponse extends JsonVO<List<Long>> {
    }
}
