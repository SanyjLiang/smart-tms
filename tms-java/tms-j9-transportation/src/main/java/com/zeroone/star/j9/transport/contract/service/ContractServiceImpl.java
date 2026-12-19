package com.zeroone.star.j9.transport.contract.service;

import com.baomidou.mybatisplus.extension.plugins.pagination.Page;import com.zeroone.star.j9.transport.contract.mapper.ContractListRow;import com.zeroone.star.j9.transport.contract.service.ContractAttachmentService;import jakarta.validation.ConstraintViolationException;import jakarta.validation.Validator;import org.springframework.beans.BeanUtils;import org.springframework.transaction.annotation.Transactional;import java.time.LocalDate;import java.time.LocalDateTime;import java.util.List;import cn.hutool.core.convert.Convert;
import com.baomidou.mybatisplus.extension.service.impl.ServiceImpl;
import com.zeroone.star.j9.transport.contract.entity.ContractDO;
import com.zeroone.star.j9.transport.contract.mapper.ContractMapper;
import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j9.contract.ContractAddDTO;
import com.zeroone.star.project.query.j9.contract.ContractQuery;
import com.zeroone.star.project.vo.j9.contract.ContractVO;
import com.zeroone.star.project.enums.ResultStatus;
import com.zeroone.star.project.exception.BusinessException;
import jakarta.annotation.Resource;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.stereotype.Service;
import java.util.Objects;

@Service
public class ContractServiceImpl extends ServiceImpl<ContractMapper, ContractDO> implements ContractService {


    @Resource
    private UserHolder userHolder;
    @Resource
    private ContractMapper mapper;
    @Resource
    private ContractAttachmentService attachments;
    @Resource
    private Validator validator;
    @Resource
    private com.zeroone.star.j9.transport.waybill.service.support.SerialNumberSupport serialNumberSupport;

    @Override
    public ContractDO getContractById(Long contractId) {
        return baseMapper.selectById(contractId);
    }

    @Override
    public Long addContract(ContractAddDTO contractAddDTO) {
        UserDTO user = userHolder.getCurrentUser();
        if (user == null) {
            throw new BusinessException(ResultStatus.PARAMS_INVALID,"无法获取当前登录用户信息");
        }
        ContractDO dto = new ContractDO();
        BeanUtils.copyProperties(contractAddDTO, dto);
        // 合同编号服务端生成（t_serial_number id=6，HT[yyyy][mm][dd][nnnn]）；调用方传了则以传入为准
        if (dto.getContractCode() == null || dto.getContractCode().isBlank()) {
            dto.setContractCode(serialNumberSupport.generate(
                    com.zeroone.star.j9.transport.waybill.service.support.SerialNumberSupport.CONTRACT_SERIAL_NUMBER_ID,
                    "合同编号规则不存在，请联系管理员"));
        }
        // 补齐数据库 NOT NULL 字段：企业ID、创建人、更新人取自登录上下文，状态按签约形式（线上待签署/线下已签署）
        dto.setEnterpriseId(user.getEnterpriseId());
        dto.setCreateUserId(Convert.toLong(user.getId()));
        dto.setUpdateUserId(Convert.toLong(user.getId()));
        // 线上签约：合同还没签，状态=0待签署；线下签约：签完才录入，状态=1已签署
        if (Integer.valueOf(1).equals(contractAddDTO.getSignType())) {
            dto.setStatus(0);
        } else {
            dto.setStatus(1);
        }
        if(save(dto)){
            return dto.getContractId();
        }else{
            return null;
        }
    }

    @Override
    public void updateContractStatus(Long contractId, Long enterpriseId) {
        ContractDO contractDO = getContractById(contractId);
        if (contractDO == null) {
            throw new BusinessException(ResultStatus.PARAMS_INVALID,"合同不存在");
        }
        // 企业归属：合同不属于当前企业时拒绝撤销
        if (!Objects.equals(contractDO.getEnterpriseId(), enterpriseId)) {
            throw new BusinessException(ResultStatus.FORBIDDEN,"无权操作该合同");
        }
        // 撤销：状态置为2已撤销
        contractDO.setStatus(2);
        if (!updateById(contractDO)) {
            throw new BusinessException(ResultStatus.FAIL,"撤销失败");
        }
    }

    /* ===== 以下为合同列表查询（合同管理1）===== */

    @Override
    @Transactional(readOnly = true)
    public PageDTO<ContractVO> queryContractList(ContractQuery query) {
        if (query == null) { throw invalid("查询参数不能为空"); }
        var violations = validator.validate(query);
        if (!violations.isEmpty()) { throw new ConstraintViolationException(violations); }
        LocalDateTime startTime = null;
        LocalDateTime endTime = null;
        List<LocalDate> dates = query.getCreateTime();
        if (dates != null && !dates.isEmpty()) {
            if (dates.size() != 2 || dates.get(0) == null || dates.get(1) == null) {
                throw invalid("创建时间范围必须包含开始日期和结束日期");
            }
            if (dates.get(0).isAfter(dates.get(1))) {
                throw invalid("开始日期不能晚于结束日期");
            }
            if (dates.get(1).equals(LocalDate.MAX)) { throw invalid("结束日期超出支持范围"); }
            startTime = dates.get(0).atStartOfDay();
            // Exclusive next-day boundary includes the entire final day, including fractional seconds.
            endTime = dates.get(1).plusDays(1).atStartOfDay();
        }
        Long enterpriseId = requireUser().getEnterpriseId();
        Page<ContractListRow> page = mapper.selectContractPage(
                new Page<>(query.getPageIndex(), query.getPageSize()), query,
                enterpriseId, startTime, endTime);
        var resolvedFiles = attachments.resolve(page.getRecords());
        List<ContractVO> rows = page.getRecords().stream().map(row -> {
            ContractVO vo = new ContractVO();
            BeanUtils.copyProperties(row, vo, "contractFile", "expirationDate");
            vo.setExpirationDate(row.getExpirationDate() == null ? null : row.getExpirationDate().toLocalDate());
            vo.setContractFile(resolvedFiles.getOrDefault(row.getContractId(), List.of()));
            return vo;
        }).toList();
        Page<ContractVO> result = new Page<>(page.getCurrent(), page.getSize(), page.getTotal());
        result.setRecords(rows);
        return PageDTO.create(result);
    }

    private BusinessException invalid(String message) {
        return new BusinessException(ResultStatus.PARAMS_INVALID, message);
    }
    private UserDTO requireUser() {
        UserDTO user = userHolder.getCurrentUser();
        if (user == null) {
            throw new BusinessException(ResultStatus.UNAUTHORIZED, "请先登录");
        }
        if (user.getEnterpriseId() == null)
        {
            throw new BusinessException(ResultStatus.FORBIDDEN, "当前账号缺少企业信息");
        }
        return user;
    }
}
