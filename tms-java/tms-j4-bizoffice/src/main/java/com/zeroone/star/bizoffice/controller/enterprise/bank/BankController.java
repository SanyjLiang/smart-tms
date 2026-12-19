package com.zeroone.star.bizoffice.controller.enterprise.bank;

import com.zeroone.star.bizoffice.annotation.OperateLog;
import com.zeroone.star.bizoffice.service.enterprise.bank.IBankService;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j4.bizoffice.enterprise.bank.BankAddDTO;
import com.zeroone.star.project.dto.j4.bizoffice.enterprise.bank.BankUpdateDTO;
import com.zeroone.star.project.j4.bizoffice.enterprise.bank.BankApis;
import com.zeroone.star.project.query.j4.bizoffice.enterprise.bank.BankQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j4.bizoffice.enterprise.bank.BankOptionVO;
import com.zeroone.star.project.vo.j4.bizoffice.enterprise.bank.BankVO;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.Parameter;
import io.swagger.v3.oas.annotations.media.Schema;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.annotation.Resource;
import org.springframework.validation.annotation.Validated;
import org.springframework.web.bind.annotation.DeleteMapping;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.PathVariable;
import org.springframework.web.bind.annotation.PostMapping;
import org.springframework.web.bind.annotation.PutMapping;
import org.springframework.web.bind.annotation.RequestBody;
import org.springframework.web.bind.annotation.RequestMapping;
import org.springframework.web.bind.annotation.RequestParam;
import org.springframework.web.bind.annotation.RestController;

import java.util.List;

/**
 * <p>
 * 描述：OA银行信息接口
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author Jboss
 * @version 1.0.0
 */
@RestController
@RequestMapping("/enterprise/bank")
@Tag(name = "银行信息", description = "银行信息查询、新建、修改接口")
@Validated
public class BankController implements BankApis {

    @Resource
    private IBankService bankService;

    /**
     * 获取银行账户列表（条件+分页）
     *
     * @param query 查询条件（关键字、创建时间区间、分页参数）
     * @return 银行账户分页数据
     */
    @GetMapping("/query-bank-list")
    @Operation(summary = "获取银行账户列表（条件+分页）", description = "按关键字（开户银行/账户名称/账号/创建人）"
            + "与创建时间区间分页查询银行账户，返回账户完整字段，用于表格展示")
    @Override
    public JsonVO<PageDTO<BankVO>> queryBankList(
            @Validated BankQuery query) {
        return JsonVO.success(bankService.listBank(query));
    }

    /**
     * 获取银行名称列表
     *
     * @param enterpriseId 企业ID，可为空
     * @return 银行选择项列表（付款选银行用）
     */
    @GetMapping("/query-bankname-list")
    @Operation(summary = "获取银行名称列表", description = "付款时选择银行用：返回未删除、未禁用的银行账户选项，"
            + "下拉框显示「开户银行 + 账号」，value 取 bankId，选中后回填付款银行/付款账户名/付款银行账号")
    @Override
    public JsonVO<List<BankOptionVO>> queryBankNameList(
            @Parameter(description = "企业ID；不传默认按当前登录企业（当前用户授权企业范围内）返回银行账户",
                    example = "1")
            @RequestParam(value = "enterpriseId", required = false) Long enterpriseId) {
        return JsonVO.success(bankService.listBankOption(enterpriseId));
    }

    /**
     * 新建银行信息
     *
     * @param bankAddDTO 新建银行信息数据
     * @return 新建结果
     */
    @PostMapping("/create-bank")
    @Operation(summary = "新建银行信息", description = "新建一条银行信息，返回操作结果")
    @OperateLog(module = "银行信息", content = "新建银行信息")
    @Override
    public JsonVO<String> addBank(
            @Validated @RequestBody BankAddDTO bankAddDTO) {
        return bankService.addBank(bankAddDTO)
                ? JsonVO.success("新建成功")
                : JsonVO.fail("新建失败");
    }

    /**
     * 编辑银行信息
     *
     * @param bankUpdateDTO 编辑银行信息数据
     * @return 编辑结果
     */
    @PutMapping("/update-bank")
    @Operation(summary = "编辑银行信息", description = "根据银行信息ID修改银行信息，返回操作结果")
    @OperateLog(module = "银行信息", content = "编辑银行信息")
    @Override
    public JsonVO<String> updateBank(
            @Validated @RequestBody BankUpdateDTO bankUpdateDTO) {
        return bankService.updateBank(bankUpdateDTO)
                ? JsonVO.success("编辑成功")
                : JsonVO.fail("银行信息不存在或编辑失败（bankId=" + bankUpdateDTO.getBankId() + "）");
    }

    /**
     * 删除银行信息
     *
     * @param bankId 银行信息ID
     * @return 删除结果
     */
    @DeleteMapping("/remove-bank/{bankId}")
    @Operation(summary = "删除银行账户", description = "根据银行信息ID删除银行账户，返回操作结果")
    @OperateLog(module = "银行信息", content = "删除银行账户")
    @Override
    public JsonVO<String> removeBank(
            @Parameter(description = "银行信息ID",
                    required = true,
                    example = "2124132801920163841",
                    schema = @Schema(type="string")
            )
            @PathVariable("bankId") Long bankId) {
        return bankService.removeBank(bankId)
                ? JsonVO.success("删除成功")
                : JsonVO.fail("银行信息不存在");
    }
}
