package com.zeroone.star.j9.transport.contract;
import com.zeroone.star.j9.transport.contract.entity.ContractDO;
import org.springframework.beans.BeanUtils;
import com.zeroone.star.j9.transport.contract.service.ContractService;
import com.zeroone.star.project.components.fastdfs.FastDfsClientComponent;
import com.zeroone.star.project.components.fastdfs.FastDfsFileInfo;
import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.dto.j9.contract.ContractAddDTO;
import com.zeroone.star.project.dto.j9.contract.ContractUpdateDTO;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.enums.ResultStatus;
import com.zeroone.star.project.exception.BusinessException;
import com.zeroone.star.project.j9.contract.ContractApis;
import com.zeroone.star.project.query.j9.contract.ContractQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j9.contract.ContractVO;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.annotation.Resource;
import jakarta.validation.Valid;
import lombok.extern.slf4j.Slf4j;
import org.springdoc.core.annotations.ParameterObject;
import org.springframework.http.HttpHeaders;
import org.springframework.http.MediaType;
import org.springframework.http.ResponseEntity;
import org.springframework.web.bind.annotation.*;
import org.springframework.web.bind.annotation.PostMapping;
import org.springframework.web.bind.annotation.RequestBody;
import org.springframework.web.bind.annotation.RequestMapping;
import org.springframework.web.bind.annotation.RestController;

import java.util.Objects;

/**
 * 合同管理控制器。
 * 提供合同列表分页查询接口。
 */
@Slf4j
@RestController
@RequestMapping("/contract")
@Tag(name = "合同管理", description = "合同管理接口")
public class ContractController implements ContractApis {

    @Resource
    private ContractService contractService;


    @Resource
    private FastDfsClientComponent fds;

    @Resource
    private UserHolder userHolder;
    /**
     * 分页获取合同列表。
     * @param query 合同查询条件及分页参数
     * @return 合同列表及分页信息
     */
    @Operation(summary = "获取合同列表（分页）", description = "根据关键字、合同状态、合同类型和创建时间范围分页查询合同列表，" + "关键字匹配合同编号、合同名称或关联订单号。")
    @GetMapping("/query-list")
    @Override
    public JsonVO<PageDTO<ContractVO>> queryContractList(
            @Valid @ParameterObject ContractQuery query) {
        return JsonVO.success(contractService.queryContractList(query));
    }

    /**
     * 创建合同。
     * @param contractAddDTO
     * @return
     */
    @Operation(summary = "创建合同", description = "创建合同")
    @PostMapping("/add")
    @Override
    public JsonVO<Long> addContract(@RequestBody @Valid ContractAddDTO contractAddDTO) {
        Long added = contractService.addContract(contractAddDTO);
        if(added != null){
            return JsonVO.create(added, ResultStatus.SUCCESS.getCode(), "创建成功");
        }
        return JsonVO.create(null, ResultStatus.FAIL.getCode(), "创建失败");
    }

    /**
     * 更新合同。
     * @param dto
     * @return
     */
    @Operation(summary = "更新合同", description = "更新合同")
    @PutMapping("/update")
    @Override
    public JsonVO<Boolean> updateContract(@RequestBody @Valid ContractUpdateDTO dto) {
        UserDTO user = userHolder.getCurrentUser();
        if (user == null) {
            return JsonVO.create(null, ResultStatus.PARAMS_INVALID.getCode(), "无法获取当前登录用户信息");
        }
        ContractDO vo = new ContractDO();
        BeanUtils.copyProperties(dto, vo);
        ContractDO contractDO = contractService.getContractById(vo.getContractId());
        if(contractDO != null){
            // 企业归属：合同不属于当前企业时拒绝操作
            if(!Objects.equals(contractDO.getEnterpriseId(), user.getEnterpriseId())){
                return JsonVO.create(false, ResultStatus.FORBIDDEN.getCode(), "无权操作该合同");
            }
            if(contractService.updateById(vo)){
                return JsonVO.create(true, ResultStatus.SUCCESS.getCode(), "更新成功");
            }
        }
        return JsonVO.create(false, ResultStatus.FAIL.getCode(), "更新失败");
    }

    /**
     * 下载合同。
     * @param contractId
     * @return
     */
    @Operation(summary = "下载合同", description = "下载合同")
    @GetMapping("/get-contract-file/{contractId}")
    @Override
    public ResponseEntity<?> getContractFile(@PathVariable Long contractId) {
        if (contractId == null || contractId <= 0) {
            return ResponseEntity.ok()
                    .body(JsonVO.create(null, ResultStatus.PARAMS_INVALID.getCode(), "合同ID必须为正数"));
        }
        ContractDO contractDO = contractService.getContractById(contractId);
        if (contractDO == null) {
            return ResponseEntity.ok()
                    .body(JsonVO.create(null, ResultStatus.PARAMS_INVALID.getCode(), "合同不存在"));
        }
        UserDTO user = userHolder.getCurrentUser();
        if (user == null) {
            return ResponseEntity.ok()
                    .body(JsonVO.create(null, ResultStatus.PARAMS_INVALID.getCode(), "无法获取当前登录用户信息"));
        }
        // 企业归属：合同不属于当前企业时拒绝下载
        if (!Objects.equals(contractDO.getEnterpriseId(), user.getEnterpriseId())) {
            return ResponseEntity.ok()
                    .body(JsonVO.create(null, ResultStatus.FORBIDDEN.getCode(), "无权操作该合同"));
        }

        String filePath = contractDO.getContractFile();
        if (filePath == null || filePath.isBlank()) {
            //线上
            return ResponseEntity.ok()
                    .body(JsonVO.create(null, ResultStatus.PARAMS_INVALID.getCode(), "该合同暂无附件"));
        }

        // 存的是  pr/contract/xx.txt：拆成组名+存储路径走 FastDFS 下载
        int split = filePath.indexOf('/');
        if (split <= 0) {
            return ResponseEntity.ok()
                    .body(JsonVO.create(null, ResultStatus.PARAMS_INVALID.getCode(), "合同附件路径格式不正确"));
        }

        byte[] fileBytes;
        try {
            fileBytes = fds.downloadFile(FastDfsFileInfo.builder()
                    .group(filePath.substring(0, split))
                    .storageId(filePath.substring(split + 1))
                    .build());
        } catch (Exception e) {
            // 内部异常细节只记日志，对外统一抛业务异常
            log.error("下载合同附件失败, contractId={}, filePath={}", contractId, filePath, e);
            throw new BusinessException(ResultStatus.FAIL,"合同附件下载失败，请稍后重试");
        }

        HttpHeaders headers = new HttpHeaders();
        headers.setContentType(MediaType.parseMediaType("application/octet-stream"));
        headers.setContentDispositionFormData("attachment", filePath.substring(filePath.lastIndexOf('/') + 1));
        return new ResponseEntity<>(fileBytes, headers, org.springframework.http.HttpStatus.OK);
    }

    /**
     * 撤销合同。
     * @param contractId
     * @return
     */
    @Operation(summary = "撤销合同")
    @PutMapping("/update-status/{contractId}")
    @Override
    public JsonVO<Boolean> updateContractStatus(@PathVariable Long contractId) {
        if(contractId == null || contractId<=0){
            return JsonVO.create(null, ResultStatus.PARAMS_INVALID.getCode(), "合同ID必须为正数");
        }
        UserDTO user = userHolder.getCurrentUser();
        if (user == null) {
            return JsonVO.create(null, ResultStatus.PARAMS_INVALID.getCode(), "无法获取当前登录用户信息");
        }
        // 查合同、企业归属校验、状态流转均在 Service 内完成，失败抛 BusinessException
        contractService.updateContractStatus(contractId, user.getEnterpriseId());
        return JsonVO.create(true, ResultStatus.SUCCESS.getCode(), "撤销成功");
    }
}