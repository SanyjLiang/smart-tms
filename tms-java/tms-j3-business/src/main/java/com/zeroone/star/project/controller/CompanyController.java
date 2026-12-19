package com.zeroone.star.project.controller;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j3.company.CompanyAddDTO;
import com.zeroone.star.project.dto.j3.company.CompanyDTO;
import com.zeroone.star.project.j3.company.CompanyApis;
import com.zeroone.star.project.query.j3.company.CompanyQuery;
import com.zeroone.star.project.service.ICompanyService;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j3.company.CompanyVO;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.Parameter;
import io.swagger.v3.oas.annotations.media.Content;
import io.swagger.v3.oas.annotations.media.ExampleObject;
import io.swagger.v3.oas.annotations.media.Schema;
import io.swagger.v3.oas.annotations.responses.ApiResponse;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.validation.Valid;
import lombok.RequiredArgsConstructor;
import org.springdoc.core.annotations.ParameterObject;
import org.springframework.validation.annotation.Validated;
import org.springframework.web.bind.annotation.*;

import java.util.List;

/**
 * <p>
 * 描述：船公司前端控制器
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author j3
 * @version 1.0.0
 */
@Validated
@RequiredArgsConstructor
@RestController
@Tag(name = "船公司", description = "业务资料 - 船公司管理")
@RequestMapping("/company")
public class CompanyController implements CompanyApis {

    private final ICompanyService companyService;

    @GetMapping("query-list")
    @Operation(summary = "获取船公司列表（条件+分页）",
            description = "支持公司名称/编号关键字、创建时间范围、状态筛选，分页参数 pageIndex/pageSize 默认 1/10")
    @ApiResponse(responseCode = "200", description = "查询成功", useReturnTypeSchema = true,
            content = @Content(mediaType = "application/json",
                    schema = @Schema(implementation = CompanyPageResponse.class),
                    examples = @ExampleObject(name = "船公司分页查询响应", value = """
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
                                    "companyId": 1001,
                                    "companyName": "中远海运集运",
                                    "companyCode": "COSCO",
                                    "contact": "王强",
                                    "contactPhone": "021-60001234",
                                    "remark": "长期合作船公司",
                                    "disabledFlag": 0,
                                    "createUserName": "张明",
                                    "createTime": "2026-11-20 10:00:00"
                                  }
                                ]
                              }
                            }
                            """)))
    @Override
    public JsonVO<PageDTO<CompanyVO>> queryCompanyList(@Valid @ParameterObject CompanyQuery query) {
        try {
            return JsonVO.success(companyService.listCompany(query));
        } catch (IllegalArgumentException | IllegalStateException e) {
            return JsonVO.fail(e.getMessage());
        }
    }

    @PostMapping("add-company")
    @Operation(summary = "新增船公司", description = "公司名称、公司编号必填；公司编号唯一，重复时返回业务异常")
    @io.swagger.v3.oas.annotations.parameters.RequestBody(required = true, description = "新增船公司请求参数",
            content = @Content(mediaType = "application/json",
                    examples = @ExampleObject(name = "新增船公司请求", value = """
                            {
                              "companyName": "中远海运集运",
                              "companyCode": "COSCO",
                              "contact": "王强",
                              "contactPhone": "021-60001234",
                              "remark": "长期合作船公司",
                              "disabledFlag": 0
                            }
                            """)))
    @ApiResponse(responseCode = "200", description = "新增成功", useReturnTypeSchema = true,
            content = @Content(mediaType = "application/json",
                    schema = @Schema(implementation = CompanyIdResponse.class),
                    examples = @ExampleObject(name = "新增船公司响应", value = "{\"code\":10000,\"message\":\"操作成功\",\"data\":1}")))
    @Override
    public JsonVO<Long> addCompany(@Valid @RequestBody CompanyAddDTO dto) {
        try {
            return JsonVO.success(companyService.addCompany(dto));
        } catch (IllegalArgumentException | IllegalStateException e) {
            return JsonVO.fail(e.getMessage());
        }
    }

    @PutMapping("modify-company")
    @Operation(summary = "修改船公司", description = "根据 companyId 更新船公司信息，公司编号不能与其他记录重复")
    @io.swagger.v3.oas.annotations.parameters.RequestBody(required = true, description = "修改船公司请求参数",
            content = @Content(mediaType = "application/json",
                    examples = @ExampleObject(name = "修改船公司请求", value = """
                            {
                              "companyId": 1001,
                              "companyName": "中远海运集运",
                              "companyCode": "COSCO",
                              "contact": "王强",
                              "contactPhone": "021-60001234",
                              "remark": "长期合作船公司",
                              "disabledFlag": 0
                            }
                            """)))
    @ApiResponse(responseCode = "200", description = "修改成功", useReturnTypeSchema = true,
            content = @Content(mediaType = "application/json",
                    schema = @Schema(implementation = CompanyIdResponse.class),
                    examples = @ExampleObject(name = "修改船公司响应", value = "{\"code\":10000,\"message\":\"操作成功\",\"data\":1}")))
    @Override
    public JsonVO<Long> modifyCompany(@Valid @RequestBody CompanyDTO dto) {
        try {
            return JsonVO.success(companyService.modifyCompany(dto));
        } catch (IllegalArgumentException | IllegalStateException e) {
            return JsonVO.fail(e.getMessage());
        }
    }

    @DeleteMapping("remove-company")
    @Operation(summary = "删除船公司", description = "支持批量删除")
    @ApiResponse(responseCode = "200", description = "删除成功", useReturnTypeSchema = true,
            content = @Content(mediaType = "application/json",
                    schema = @Schema(implementation = CompanyRemoveResponse.class),
                    examples = @ExampleObject(name = "删除船公司响应", value = "{\"code\":10000,\"message\":\"操作成功\",\"data\":[1,2]}")))
    @Override
    public JsonVO<List<Long>> removeCompany(
            @Parameter(description = "要删除的船公司编号", required = true, example = "[1,2]")
            @RequestParam("ids") List<Long> ids) {
        try {
            return JsonVO.success(companyService.removeCompany(ids));
        } catch (IllegalArgumentException | IllegalStateException e) {
            return JsonVO.fail(e.getMessage());
        }
    }

    /**
     * Knife4j 使用的船公司分页响应结构。
     */
    public static class CompanyPageResponse extends JsonVO<PageDTO<CompanyVO>> {
    }

    /**
     * Knife4j 使用的船公司编号响应结构。
     */
    public static class CompanyIdResponse extends JsonVO<Long> {
    }

    /**
     * Knife4j 使用的批量删除响应结构。
     */
    public static class CompanyRemoveResponse extends JsonVO<List<Long>> {
    }
}
