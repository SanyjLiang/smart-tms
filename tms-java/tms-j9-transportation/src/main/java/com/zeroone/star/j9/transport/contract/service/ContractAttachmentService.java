package com.zeroone.star.j9.transport.contract.service;

import com.fasterxml.jackson.core.JsonProcessingException;
import com.fasterxml.jackson.databind.JsonNode;
import com.fasterxml.jackson.databind.ObjectMapper;
import com.zeroone.star.j9.transport.contract.mapper.ContractListRow;
import com.zeroone.star.j9.transport.contract.mapper.ContractMapper;
import com.zeroone.star.project.enums.ResultStatus;
import com.zeroone.star.project.exception.BusinessException;
import com.zeroone.star.project.vo.j9.contract.ContractVO.ContractFileVO;
import org.springframework.beans.BeanUtils;
import org.springframework.beans.factory.annotation.Value;
import org.springframework.stereotype.Service;
import org.springframework.util.StringUtils;

import java.util.*;

/**
 * 合同附件处理。
 * 将存储的 JSON、文件 ID 或存储键转换为附件返回对象。
 */
@Service
public class ContractAttachmentService {

    private final ContractMapper mapper;
    private final ObjectMapper objectMapper;
    private final String fileBaseUrl;

    public ContractAttachmentService(
            ContractMapper mapper,
            ObjectMapper objectMapper,
            @Value("${transport.contract.file-base-url:/file/}") String fileBaseUrl) {
        this.mapper = mapper;
        this.objectMapper = objectMapper;
        this.fileBaseUrl = fileBaseUrl;
    }

    public Map<Long, List<ContractFileVO>> resolve(List<ContractListRow> rows) {
        Map<Long, List<ContractFileVO>> result = new HashMap<>();
        Set<Long> ids = new LinkedHashSet<>();
        Set<String> keys = new LinkedHashSet<>();

        for (ContractListRow row : rows) {
            List<ContractFileVO> references = parse(row.getContractFile());
            result.put(row.getContractId(), references);

            for (ContractFileVO file : references) {
                if (file.getFileId() != null) {
                    ids.add(file.getFileId());
                }
                if (StringUtils.hasText(file.getFileKey())) {
                    keys.add(file.getFileKey());
                }
            }
        }

        Map<Long, ContractFileVO> byId = new HashMap<>();
        Map<String, ContractFileVO> byKey = new HashMap<>();

        if (!ids.isEmpty() || !keys.isEmpty()) {
            for (ContractFileVO file : mapper.selectFiles(
                    new ArrayList<>(ids), new ArrayList<>(keys))) {
                byId.put(file.getFileId(), file);
                byKey.put(file.getFileKey(), file);
            }
        }

        for (List<ContractFileVO> references : result.values()) {
            for (ContractFileVO file : references) {
                ContractFileVO stored = file.getFileId() == null
                        ? byKey.get(file.getFileKey())
                        : byId.get(file.getFileId());

                if (stored != null) {
                    // t_file 中没有 file_url，保留附件中已存储的 URL。
                    BeanUtils.copyProperties(stored, file, "fileUrl");
                }

                if (!StringUtils.hasText(file.getFileUrl())
                        && StringUtils.hasText(file.getFileKey())) {
                    String key = file.getFileKey();
                    file.setFileUrl(isUrl(key) ? key : joinUrl(fileBaseUrl, key));
                }
            }
        }

        return result;
    }

    private List<ContractFileVO> parse(String raw) {
        List<ContractFileVO> files = new ArrayList<>();
        if (!StringUtils.hasText(raw)) {
            return files;
        }

        String value = raw.trim();
        if (value.startsWith("[") || value.startsWith("{")) {
            try {
                JsonNode root = objectMapper.readTree(value);
                if (root.isArray()) {
                    for (JsonNode node : root) {
                        addNode(node, files);
                    }
                } else {
                    addNode(root, files);
                }
            } catch (JsonProcessingException exception) {
                throw new BusinessException(
                        ResultStatus.SERVER_ERROR,
                        "合同附件存储数据不是有效的JSON");
            }
        } else {
            for (String token : value.split(",")) {
                addReference(token.trim(), files);
            }
        }

        return files;
    }

    private void addNode(JsonNode node, List<ContractFileVO> files)
            throws JsonProcessingException {
        if (node.isObject()) {
            files.add(objectMapper.treeToValue(node, ContractFileVO.class));
        } else if (node.isTextual() || node.isIntegralNumber()) {
            addReference(node.asText(), files);
        } else if (!node.isNull()) {
            throw new BusinessException(
                    ResultStatus.SERVER_ERROR,
                    "合同附件包含不支持的数据类型");
        }
    }

    private void addReference(String token, List<ContractFileVO> files) {
        if (token.isBlank()) {
            return;
        }

        ContractFileVO file = new ContractFileVO();
        if (token.matches("[0-9]+")) {
            try {
                file.setFileId(Long.valueOf(token));
            } catch (NumberFormatException exception) {
                throw new BusinessException(
                        ResultStatus.SERVER_ERROR,
                        "合同附件ID超出有效范围");
            }
        } else if (isUrl(token)) {
            file.setFileUrl(token);
        } else {
            file.setFileKey(token);
        }

        files.add(file);
    }

    private boolean isUrl(String value) {
        return value.startsWith("https://") || value.startsWith("http://");
    }

    private String joinUrl(String base, String key) {
        return base.replaceAll("/+$", "") + "/" + key.replaceAll("^/+", "");
    }
}