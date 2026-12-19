package com.zeroone.star.statistics.service.impl;

import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.query.j10.operation.CapitalFlowPageQuery;
import com.zeroone.star.project.query.j10.operation.CapitalFlowSummaryQuery;
import com.zeroone.star.project.vo.j10.operation.CapitalFlowSummaryVO;
import com.zeroone.star.project.vo.j10.operation.FlowVoucherVO;
import com.zeroone.star.project.vo.j10.operation.PayFlowVO;
import com.zeroone.star.project.vo.j10.operation.ReceiveFlowVO;
import com.zeroone.star.statistics.entity.PayFlowRow;
import com.zeroone.star.statistics.entity.ReceiveFlowRow;
import com.zeroone.star.statistics.enums.CheckStatusEnum;
import com.zeroone.star.statistics.enums.FlowAuditStatusEnum;
import com.zeroone.star.statistics.mapper.FlowVoucherMapper;
import com.zeroone.star.statistics.mapper.PayOrderMapper;
import com.zeroone.star.statistics.mapper.ReceiveOrderVerificationMapper;
import com.zeroone.star.statistics.service.CapitalFlowService;
import lombok.RequiredArgsConstructor;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

import java.util.Arrays;
import java.util.List;
import java.util.Map;
import java.util.function.Function;
import java.util.stream.Collectors;
import java.util.stream.Stream;

@Service
@RequiredArgsConstructor
public class CapitalFlowServiceImpl implements CapitalFlowService {

    private final ReceiveOrderVerificationMapper verificationMapper;
    private final PayOrderMapper payOrderMapper;
    private final FlowVoucherMapper voucherMapper;
    private final MsCapitalFlowConvertMapper convertMapper;

    @Override
    @Transactional(readOnly = true)
    public PageDTO<ReceiveFlowVO> queryReceiveFlow(CapitalFlowPageQuery query, long enterpriseId) {
        Page<ReceiveFlowRow> page = verificationMapper.selectReceiveFlowPage(
                new Page<>(query.getPageIndex(), query.getPageSize()),
                query, enterpriseId, CheckStatusEnum.CANCEL.getValue());

        Map<String, FlowVoucherVO> vouchersByKey =
                loadVouchers(page.getRecords().stream().map(ReceiveFlowRow::getAttachment));
        List<ReceiveFlowVO> rows = page.getRecords().stream().map(row -> {
            ReceiveFlowVO result = convertMapper.toReceiveFlowVO(row);
            result.setAttachments(resolveVouchers(row.getAttachment(), vouchersByKey));
            return result;
        }).toList();
        return new PageDTO<>(page.getCurrent(), page.getSize(), page.getTotal(), page.getPages(), rows);
    }

    @Override
    @Transactional(readOnly = true)
    public PageDTO<PayFlowVO> queryPayFlow(CapitalFlowPageQuery query, long enterpriseId) {
        Page<PayFlowRow> page = payOrderMapper.selectPayFlowPage(
                new Page<>(query.getPageIndex(), query.getPageSize()),
                query, enterpriseId, FlowAuditStatusEnum.REJECT.getValue());

        Map<String, FlowVoucherVO> vouchersByKey =
                loadVouchers(page.getRecords().stream().map(PayFlowRow::getAttachment));
        List<PayFlowVO> rows = page.getRecords().stream().map(row -> {
            PayFlowVO result = convertMapper.toPayFlowVO(row);
            result.setAttachments(resolveVouchers(row.getAttachment(), vouchersByKey));
            return result;
        }).toList();
        return new PageDTO<>(page.getCurrent(), page.getSize(), page.getTotal(), page.getPages(), rows);
    }

    @Override
    @Transactional(readOnly = true)
    public CapitalFlowSummaryVO queryCapitalFlowSummary(CapitalFlowSummaryQuery query, long enterpriseId) {
        CapitalFlowSummaryVO result = new CapitalFlowSummaryVO();
        result.setReceiveAmount(verificationMapper.sumReceiveFlowAmount(
                query, enterpriseId, CheckStatusEnum.CANCEL.getValue()));
        result.setPayAmount(payOrderMapper.sumVerifiedPayFlowAmount(
                query, enterpriseId, FlowAuditStatusEnum.REJECT.getValue()));
        return result;
    }

    private Map<String, FlowVoucherVO> loadVouchers(Stream<String> attachments) {
        List<String> fileKeys = attachments.flatMap(attachment -> voucherKeys(attachment).stream())
                .distinct()
                .toList();
        return fileKeys.isEmpty()
                ? Map.of()
                : voucherMapper.selectVoucherFiles(fileKeys).stream()
                        .collect(Collectors.toMap(FlowVoucherVO::getFileKey, Function.identity()));
    }

    private static List<FlowVoucherVO> resolveVouchers(String attachment, Map<String, FlowVoucherVO> vouchersByKey) {
        return voucherKeys(attachment).stream()
                .map(fileKey -> {
                    FlowVoucherVO voucher = vouchersByKey.get(fileKey);
                    if (voucher != null) {
                        return voucher;
                    }
                    FlowVoucherVO missingMetadata = new FlowVoucherVO();
                    missingMetadata.setFileKey(fileKey);
                    return missingMetadata;
                })
                .toList();
    }

    private static List<String> voucherKeys(String attachment) {
        if (attachment == null || attachment.isBlank()) {
            return List.of();
        }
        return Arrays.stream(attachment.split(","))
                .map(String::trim)
                .filter(key -> !key.isEmpty())
                .distinct()
                .toList();
    }
}
