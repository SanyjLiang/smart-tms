#!bin/bash
nginx_dir='/home/nginx/html/h5'
docker stop nginx
echo '----stop nginx----'
rm -rf ${nginx_dir}
echo '----rm html dir----'
mv dist/build/h5 ${nginx_dir}
echo '----mv dist dir to html dir----'
docker start nginx
echo '----start nginx----'