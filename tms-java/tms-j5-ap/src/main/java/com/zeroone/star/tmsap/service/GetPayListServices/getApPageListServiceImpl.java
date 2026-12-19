package com.zeroone.star.tmsap.service.GetPayListServices;

import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.query.j5.ap.GetApPageListQuery;
import com.zeroone.star.project.vo.j5.ap.GetApPageListVO;
import com.zeroone.star.tmsap.mapper.yyzqmapper.YYZQMapper;
import jakarta.annotation.Resource;
import org.springframework.stereotype.Service;

@Service
public class getApPageListServiceImpl implements getApPageListService{
    @Resource
    private YYZQMapper yyzqmapper;
    @Override
    public PageDTO<GetApPageListVO> getApPageList(GetApPageListQuery query) {
        Page<GetApPageListVO> page = new Page<>(query.getPageIndex(), query.getPageSize());
        Page<GetApPageListVO> resultPage = yyzqmapper.getApPageList(page, query);
        return PageDTO.create(resultPage);
    }
}
